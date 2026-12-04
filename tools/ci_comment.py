#!/usr/bin/env python3
"""Render the pull request comment from `check_pr.py --json` output.

    python tools/ci_comment.py result.json --sha <commit> --run-url <url> [--quality quality.json]
        [--case-labels case_labels.json] [--lint lint.json] [--format format.json]

A missing or unreadable result file renders as a failure that ran no checks, which is
what a CI run that stopped before the gate looks like. The input is produced by the
pull request's own code, so every value is checked and escaped here before it reaches
the comment.
"""
from __future__ import annotations

import argparse
import json
import re
import urllib.parse
from pathlib import Path

MARKER = "<!-- pso-ci -->"
PASS, FAIL, SKIP = "✅", "❌", "➖"

CHECKS = {
    "build": "Build + DOL SHA-1",
    "report_delta": "No regressions (`report_delta --check`)",
    "link_units": "Linked units still link",
    "sym_sync": "`symbols.txt` follows the source",
    "fused_marks": "Every fused multiply-add is written in the source",
    "shared_inlines": "Inlines other units call are `SHARED_INLINE`",
}
METRICS = [
    ("metrics", "matched_data", "Matched data (bytes)"),
    ("metrics", "complete_data", "Complete data (bytes)"),
    ("metrics", "matched_code", "Matched code (bytes)"),
    ("metrics", "complete_code", "Complete code (bytes)"),
    ("metrics", "matched_functions", "Matched functions"),
    ("structure", "linked_units", "Linked units"),
]


def text(value: object, limit: int = 300) -> str:
    """One line of untrusted text, safe inside a table cell."""
    value = re.sub(r"\s+", " ", str(value))[:limit]
    value = value.replace("&", "&amp;").replace("@", "@​").replace("|", "\\|").replace("<", "&lt;").replace(">", "&gt;")
    return value


def block(value: object, limit: int = 6000) -> str:
    """Untrusted multi-line text, safe inside a fenced code block."""
    return str(value)[-limit:].replace("`", "ˋ").replace("@", "@​")


def number(value: object) -> int | None:
    return value if isinstance(value, int) and not isinstance(value, bool) else None


def delta_cell(value: int) -> str:
    return f"**{value:+,}**" if value else "0"


def code(value: object, limit: int = 120) -> str:
    """Untrusted text as an inline code span, safe inside a table cell."""
    value = re.sub(r"\s+", " ", str(value))[:limit].replace("`", "ˋ").replace("|", "\\|").strip()
    return f"`{value}`" if value else ""


def item_code(value: object, limit: int = 200) -> str:
    """Untrusted text as an inline code span in a list item (outside a table, `|` needs no escape)."""
    value = re.sub(r"\s+", " ", str(value))[:limit].replace("`", "ˋ").strip()
    return f"`{value}`" if value else ""


def signed(value: int) -> str:
    return f"**{value:+,}**".replace("-", "−") if value else "0"


QUALITY_DOC = "CONTRIBUTING.md#source-quality"
QUALITY_ROWS = 30   # findings and renames listed in the comment; the run log has the rest
QUALITY_LINKS = 8   # lines linked per new finding


def counts(row: object, *keys: str) -> tuple[int, ...] | None:
    values = tuple(number(row.get(k)) for k in keys) if isinstance(row, dict) else (None,)
    return None if None in values else values


def listed(value: dict, key: str) -> list[dict]:
    items = value.get(key)
    return [item for item in items if isinstance(item, dict)] if isinstance(items, list) else []


def plural(n: int, one: str, many: str | None = None) -> str:
    return f"{n:,} {one if n == 1 else many or one + 's'}"


def before_after(base: int, head: int) -> str:
    return f"{base:,} → **{head:,}**" if head != base else f"{head:,}"


def examples(value: object) -> str:
    """`a`, `b` for an example listing several spellings; one span when a comma is inside parentheses."""
    pieces = str(value or "")[:80].split(", ")
    if any(piece.count("(") != piece.count(")") for piece in pieces):
        pieces = [", ".join(pieces)]
    return ", ".join(filter(None, (code(piece, 60) for piece in pieces)))


def quality_table(rows: list[dict], categories: bool = True) -> list[str]:
    """One row per check: what it finds with an example, the tree's count before and after the pull request, and
    what the pull request's lines removed and added. With categories, each category opens with a heading row."""
    out = ["| Check | Before → after | Removed | Added |", "|---|---|---:|---:|"]
    last = None
    for row in rows:
        base, head, added, removed = counts(row, "base", "head", "added", "removed")
        category = text(row.get("category") or row.get("group"), 60)
        if categories and category != last:
            out.append(f"| **{category}** | | | |")
        last = category
        example = examples(row.get("example"))
        name = text(row.get("name") or row.get("key"), 80) + (f" ({example})" if example else "")
        out.append(f"| {name} | {before_after(base, head)} | {removed:,} | {added:,} |")
    return out


def changed(row: dict) -> bool:
    """The pull request removed or added findings of this check, or moved its tree count."""
    base, head, added, removed = counts(row, "base", "head", "added", "removed")
    return bool(added or removed or head != base)


def render_quality(quality: dict | None, repo: str) -> list[str]:
    """The advisory source quality section, from `source_quality.py --json` (run by master's copy of the
    script over the pull request's merge commit, whose text is untrusted)."""
    lines = ["", "### Source quality"]
    total = counts((quality or {}).get("total"), "base", "head", "added", "removed")
    if total is None:
        return lines + ["", "Not measured for this run (see the run log). Check locally with "
                        "`python tools/source_quality.py`."]
    head = quality.get("head_commit")
    head = head if isinstance(head, str) and re.fullmatch(r"[0-9a-f]{40}", head) else ""

    def link(path: str, line: int, label: str) -> str:
        if repo and head:
            return f"[{code(label)}](https://github.com/{repo}/blob/{head}/{urllib.parse.quote(path)}#L{line})"
        return code(label)

    rows = [r for r in listed(quality, "categories") if counts(r, "base", "head", "added", "removed")]
    debt = [r for r in rows if r.get("group") != "ownership"]
    owned = [r for r in rows if r.get("group") == "ownership"]
    base, after, added, removed = total
    files = number(quality.get("files_changed")) or 0
    total_row = f"| **Total debt** | **{base:,} → {after:,}** | **{removed:,}** | **{added:,}** |"
    owned_title = "**Members in the wrong class**, read from the class declarations (not in the total):"
    moved = [r for r in debt if changed(r)]
    if not moved and not any(changed(r) for r in owned):
        lines += ["", f"Advisory: never fails a pull request. **No change in any check**; the tree stays at {after:,}."]
    else:
        lines += ["", f"Advisory: never fails a pull request. **Debt {signed(after - base).strip('*')}**: "
                  f"this pull request removes {removed:,} and adds {added:,} across "
                  f"{plural(files, 'changed source file')}; the tree goes from {base:,} to {after:,}."]
    if moved:   # what this pull request did, the largest change first
        lines += [""] + quality_table(sorted(moved, key=lambda r: -sum(counts(r, "added", "removed"))),
                                      categories=False) + [total_row]
    if any(changed(r) for r in owned):
        lines += ["", owned_title, ""] + quality_table([r for r in owned if changed(r)], categories=False)
    if debt:   # every check with the tree's count, one click away
        lines += ["", f"<details><summary>All {len(debt) + len(owned)} checks by category</summary>", ""]
        lines += quality_table(debt) + [total_row]
        if owned:
            lines += ["", owned_title, ""] + quality_table(owned, categories=False)
        lines.append("</details>")

    new = listed(quality, "new")
    if new:
        names = {r.get("key"): r.get("name") for r in rows}
        spots: dict[tuple[str, str], list[tuple[str, int]]] = {}
        for f in new:
            if isinstance(f.get("path"), str) and number(f.get("line")):
                spots.setdefault((str(f.get("key")), str(f.get("text"))), []).append((f["path"], f["line"]))
        lines += ["", f"<details><summary>{plural(len(new), 'new finding')} on lines this pull request adds"
                  "</summary>", "", "| Check | Text | Where |", "|---|---|---|"]
        for (key, found), where in list(spots.items())[:QUALITY_ROWS]:
            places, path = [], None
            for spot_path, line in where[:QUALITY_LINKS]:
                label = f"{spot_path.rsplit('/', 1)[-1]}:{line}" if spot_path != path else f":{line}"
                places.append(link(spot_path, line, label))
                path = spot_path
            more = f" … {len(where) - QUALITY_LINKS:,} more" if len(where) > QUALITY_LINKS else ""
            lines.append(f"| {text(names.get(key) or key, 60)} | {code(found, 80)} | {' '.join(places)}{more} |")
        if len(spots) > QUALITY_ROWS:
            lines.append(f"| … {len(spots) - QUALITY_ROWS:,} more in the run log | | |")
        fixes = {r.get("key"): r.get("fix") for r in rows if isinstance(r.get("fix"), str)}
        hints = [key for key in dict.fromkeys(key for key, _ in spots) if fixes.get(key)]
        if hints:   # what to write instead, for each check this pull request adds findings to
            lines += ["", "How to fix:"] + [f"- **{text(names.get(key) or key, 60)}**: {text(fixes[key])}"
                                            for key in hints]
        lines.append("</details>")

    renames = listed(quality, "renames")
    flagged = [r for r in renames if r.get("flags")]
    if renames:
        shown = (flagged or renames)[:QUALITY_ROWS]
        lines += ["", f"<details><summary>{plural(len(renames), 'renamed symbol')}, {len(flagged):,} flagged"
                  "</summary>", "", "| Address | Old | New | Flag |", "|---|---|---|---|"]
        lines += [f"| {code(r.get('address'), 12)} | {code(r.get('old'))} | {code(r.get('new'))} | "
                  f"{text('; '.join(str(x) for x in r.get('flags') or []), 200)} |" for r in shown]
        rest = len(flagged or renames) - len(shown)
        if rest > 0:
            lines.append(f"| … {rest:,} more in the run log | | | |")
        lines.append("</details>")

    for key, one, many in (("added_symbols", "new symbol with a flat or placeholder name",
                            "new symbols with a flat or placeholder name"),
                           ("stale_force_active", "`force_active` or `extract` entry left naming no symbol",
                            "`force_active` or `extract` entries left naming no symbol")):
        items = listed(quality, key)
        if items:
            names = ", ".join(code(r.get("name"), 80) for r in items[:QUALITY_ROWS])
            more = f", … {len(items) - QUALITY_ROWS:,} more" if len(items) > QUALITY_ROWS else ""
            lines += ["", f"{plural(len(items), one, many)}: {names}{more}"]

    doc = f"https://github.com/{repo}/blob/master/{QUALITY_DOC}" if repo else QUALITY_DOC
    lines += ["", f"What each check finds and what to write instead: [Source quality]({doc}). "
              "`python tools/source_quality.py` prints the same report locally."]
    return lines


def render_case_labels(found: dict | None, repo: str) -> list[str]:
    """The report-only numbered case label section, from `case_labels.py --base ... --json` (run by master's copy
    of the script over the pull request's merge commit, whose text is untrusted)."""
    lines = ["", "### Numbered case labels"]
    least = number((found or {}).get("min"))
    keys = ("counted_switches", "counted_labels", "numbered")
    before, after = (counts((found or {}).get(side), *keys) for side in ("base", "head"))
    if least is None or before is None or after is None:
        return lines + ["", "Not measured for this run (see the run log). Check locally with "
                        "`python tools/case_labels.py`."]
    head = found.get("head_commit")
    head = head if isinstance(head, str) and re.fullmatch(r"[0-9a-f]{40}", head) else ""
    new = listed(found, "new")
    lines += ["", "Report only, not in the debt total: `switch` statements whose labels are bare numbers "
              "(`case 3:`). Where the executable names the values, an enum says what they are.", "",
              "| Count | Before → after |", "|---|---:|"]
    labels = (f"Switches with {least}+ numbered labels", "Numbered labels in those switches", "All numbered labels")
    lines += [f"| {label} | {before_after(b, a)} |" for label, b, a in zip(labels, before, after)]
    if new:
        title = plural(len(new), "new or changed switch", "new or changed switches")
        lines += ["", f"<details><summary>{title} with {least}+ numbered labels</summary>", "", "| Where | Subject | Numbered | Values |", "|---|---|---:|---|"]
        for row in new[:QUALITY_ROWS]:
            path, line = row.get("path"), number(row.get("line"))
            label = f"{path.rsplit('/', 1)[-1] if isinstance(path, str) else ''}:{line or ''}"
            where = (f"[{code(label)}](https://github.com/{repo}/blob/{head}/{urllib.parse.quote(path)}#L{line})"
                     if repo and head and isinstance(path, str) and line else code(label))
            values = [v for v in row.get("values") or [] if number(v) is not None] \
                if isinstance(row.get("values"), list) else []
            shown = ", ".join(str(v) if -10 < v < 10 else hex(v) for v in values[:12])
            more = ", …" if len(values) > 12 else ""
            lines.append(f"| {where} | {code(row.get('subject') or '', 60)} | {len(values):,} | {code(shown)}{more} |")
        if len(new) > QUALITY_ROWS:
            lines.append(f"| … {len(new) - QUALITY_ROWS:,} more in the run log | | | |")
        lines.append("</details>")
    lines += ["", "`python tools/case_labels.py` lists them by directory, by subject and by size."]
    return lines


def render_lint(found: dict | None, repo: str) -> list[str]:
    """The report-only lint section, from `tools/lint/run.py --base ... --json` (run by master's copy of the lint
    over the pull request's merge commit, whose text is untrusted)."""
    lines = ["", "### Lint"]
    rules = (found or {}).get("rules")
    rows = {}
    if isinstance(rules, dict):
        for name, row in rules.items():
            pair = counts(row, "base", "head")
            if pair is not None:
                rows[str(name)] = pair
    if not rows:
        return lines + ["", "Not measured for this run (see the run log). Check locally with "
                        "`python3 tools/lint/run.py`."]
    head = found.get("head_commit")
    head = head if isinstance(head, str) and re.fullmatch(r"[0-9a-f]{40}", head) else ""
    new = listed(found, "new")
    lines += ["", "Report only: config and source checks that need no build (`tools/lint/`).", "",
              "| Rule | Before → after |", "|---|---:|"]
    lines += [f"| {code(name, 60)} | {before_after(b, a)} |" for name, (b, a) in sorted(rows.items())]
    if new:
        lines += ["", f"<details><summary>{plural(len(new), 'new finding')}</summary>", "",
                  "| Where | Rule | Finding |", "|---|---|---|"]
        for row in new[:QUALITY_ROWS]:
            path, line = row.get("path"), number(row.get("line"))
            label = f"{path if isinstance(path, str) else ''}:{line or ''}"
            where = (f"[{code(label)}](https://github.com/{repo}/blob/{head}/{urllib.parse.quote(path)}#L{line})"
                     if repo and head and isinstance(path, str) and line else code(label))
            lines.append(f"| {where} | {code(row.get('rule') or '', 60)} | {text(row.get('message') or '', 200)} |")
        if len(new) > QUALITY_ROWS:
            lines.append(f"| … {len(new) - QUALITY_ROWS:,} more in the run log | | |")
        lines.append("</details>")
    lines += ["", "`python3 tools/lint/run.py --base origin/master` lists what a branch adds."]
    return lines


def format_state(found: dict | None) -> tuple[bool | None, list[str], list[str]]:
    """(whether game code is formatted, the files that are not, the failures) from `tools/lint/format.py --check
    --json`, written by the pull request's own code: None when the result is missing or malformed."""
    unformatted, failed = (found or {}).get("unformatted"), (found or {}).get("failed")
    if not isinstance(unformatted, list) or not isinstance(failed, list):
        return None, [], []
    files, failed = [str(f) for f in unformatted], [str(f) for f in failed]
    return not files and not failed, files, failed


def render(result: dict | None, sha: str, run_url: str, quality: dict | None = None,
           measured: bool = False, repo: str = "", case_labels: dict | None = None,
           labels_measured: bool = False, lint: dict | None = None, lint_measured: bool = False,
           formatting: dict | None = None, format_measured: bool = False) -> str:
    checks = {c.get("name"): c for c in (result or {}).get("checks", []) if isinstance(c, dict)}
    passed = isinstance(result, dict) and result.get("result") == "pass" and checks.get("build", {}).get("ok") is True
    formatted, unformatted, format_failed = format_state(formatting) if format_measured else (None, [], [])
    passed = passed and formatted is not False
    sha = re.sub(r"[^0-9a-f]", "", sha)[:10]
    lines = [MARKER, f"### {PASS if passed else FAIL} CI {'passed' if passed else 'failed'}"
             + (f" · `{sha}`" if sha else "") + (f" · [run]({run_url})" if run_url else ""), ""]
    quality_lines = render_quality(quality, repo) if measured else []
    quality_lines += render_case_labels(case_labels, repo) if labels_measured else []
    quality_lines += render_lint(lint, repo) if lint_measured else []
    format_lines = []
    if format_measured:
        mark = PASS if formatted is True else FAIL if formatted is False else SKIP
        problems = ([f"{plural(len(unformatted), 'file')} not formatted"] if unformatted else []) + \
            ([f"the check did not finish ({plural(len(format_failed), 'error')})"] if format_failed else [])
        reason = (" " + "; ".join(problems) + "; run `python3 tools/lint/format.py` with clang-format 19.1.7 "
                  "(`pip install clang-format==19.1.7`)" if formatted is False else
                  " not reported (see the run log)" if formatted is None else "")
        format_lines = [f"| Game code follows `tools/lint/clang-format.yml` | {mark}{text(reason)} |"]
        listed_items = [item_code(f) for f in unformatted] + [f"{item_code(f)} (error)" for f in format_failed]
        if listed_items:
            format_lines += ["", "<details><summary>Files that are not formatted or could not be checked</summary>", ""]
            format_lines += [f"- {item}" for item in listed_items[:QUALITY_ROWS]]
            if len(listed_items) > QUALITY_ROWS:
                format_lines.append(f"- … {len(listed_items) - QUALITY_ROWS:,} more in the run log")
            format_lines.append("</details>")
    if result is None:
        lines.append("The run stopped before the gate wrote its results; see the run log.")
        if format_lines:
            lines += ["", "| Check | Result |", "|---|:---:|"] + format_lines
        return "\n".join(lines + quality_lines) + "\n"

    lines += ["| Check | Result |", "|---|:---:|"]
    for name, label in CHECKS.items():
        c = checks.get(name, {})
        ok = c.get("ok")
        mark = PASS if ok is True else FAIL if ok is False else SKIP
        reason = f" {text(c['reason'])}" if ok is False and c.get("reason") else ""
        lines.append(f"| {label} | {mark}{reason} |")
    lines += format_lines[:1]

    delta = result.get("delta")
    if isinstance(delta, dict):
        rows = []
        for group, key, label in METRICS:
            row = (delta.get(group) or {}).get(key) or {}
            before, after, change = (number(row.get(k)) for k in ("before", "after", "delta"))
            if None not in (before, after, change):
                rows.append(f"| {label} | {before:,} | {after:,} | {delta_cell(change)} |")
        if rows:
            lines += ["", "| Metric | Base | PR | Δ |", "|---|---:|---:|---:|"] + rows
        counts = []
        for key, label in (("new_matches", "new exact functions"), ("regressions", "function regressions"),
                           ("renamed_functions", "renamed functions")):
            if isinstance(delta.get(key), list):
                counts.append(f"{len(delta[key])} {label}")
        if counts:
            lines += ["", ", ".join(counts).capitalize() + "."]
        failures = delta.get("failures")
        if isinstance(failures, list) and failures:
            lines += [""] + [f"- {FAIL} {text(f)}" for f in failures[:20]]

    lines += format_lines[1:]

    failed = [c for c in checks.values() if c.get("ok") is False and c.get("output")]
    for c in failed:
        lines += ["", f"<details><summary>{text(CHECKS.get(c.get('name'), c.get('name'))).replace('`', '')} output</summary>", "",
                  "```", block(c["output"]), "```", "</details>"]
    return "\n".join(lines + quality_lines) + "\n"


def load(path: Path) -> dict | None:
    try:
        value = json.loads(path.read_text())
    except (OSError, ValueError):
        return None
    return value if isinstance(value, dict) else None


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("result", type=Path)
    parser.add_argument("--sha", default="")
    parser.add_argument("--run-url", default="")
    parser.add_argument("--quality", type=Path, help="source_quality.py --json output (missing: not measured)")
    parser.add_argument("--case-labels", type=Path,
                        help="case_labels.py --base ... --json output (missing: not measured)")
    parser.add_argument("--lint", type=Path, help="tools/lint/run.py --base ... --json output (missing: not measured)")
    parser.add_argument("--format", type=Path,
                        help="tools/lint/format.py --check --json output from CI's format job (missing: not reported)")
    args = parser.parse_args()
    result, quality = load(args.result), load(args.quality) if args.quality else None
    case_labels = load(args.case_labels) if args.case_labels else None
    lint = load(args.lint) if args.lint else None
    formatting = load(args.format) if args.format else None
    found = re.fullmatch(r"https://github\.com/([\w.-]+/[\w.-]+)/actions/runs/\d+(/attempts/\d+)?", args.run_url)
    run_url, repo = (args.run_url, found[1]) if found else ("", "")
    print(render(result, args.sha, run_url, quality, measured=args.quality is not None, repo=repo,
                 case_labels=case_labels, labels_measured=args.case_labels is not None, lint=lint,
                 lint_measured=args.lint is not None, formatting=formatting,
                 format_measured=args.format is not None), end="")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
