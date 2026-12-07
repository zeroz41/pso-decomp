#!/usr/bin/env python3
"""Remove `#pragma` lines that leave a unit's object unchanged.

Many game units carry `#pragma push ... pop` regions and single pragmas
(`opt_common_subs off`, `dont_inline off`, `fp_contract on`, ...) that the
code compiles the same without. This tries removing them and keeps a removal
only when the unit's object stays identical: every section's bytes and header
(code, data, relocations, symbol and string tables, `.comment`) except the
line and debug sections, which only move with the line numbers.

Per file:
1. compile the unchanged source into the work directory with the unit's exact
   command (`ninja -t commands <object>`, last line) and compare it with the
   built object, which proves the recipe (a fresh compile of the unchanged
   source is the reference either way);
2. try removing all of the file's pragmas at once;
3. otherwise try each `push ... pop` block whole (push, pop and everything
   inside), each `K <value>` ... `K reset` pair and each single pragma, keeping
   every removal that compiles the same on top of the ones already kept; inside
   a block that must stay, try its parts the same way, and drop its
   `push`/`pop` once nothing it scopes is left between them (only whole
   `push ... pop` blocks and `K <value>` ... `K reset` pairs, which restore
   their own settings);
4. re-verify the file with all kept removals together.

A comment directly above a removed pragma that explains it (it names a pragma
or the code generation it controls) goes with it, and the blank lines a
removal leaves collapse. Only `.c`/`.cpp` files are edited (never headers),
each in place by one worker and always restored on failure or interrupt;
without `--apply` every file is restored. A pragma inside an `#if` branch
other than `#ifdef __MWERKS__` is left alone: the build may not compile it,
so an unchanged object proves nothing about it.

    prune_pragmas.py [paths ...] --work DIR [--apply] [-j N]

`paths` default to src/pso; middleware/ and libs/ paths work the same way
(each unit with its own command). `--work` (or $PRUNE_PRAGMAS_WORK) is a
scratch directory outside the build tree for the trial objects and the
backups.

Headers are taken only when named as files or under an include/ path. A
header's pragmas reach every unit that includes it, so each trial compiles
all of them (the units whose `ninja -t deps` name the header) and a removal
stays only when every one is unchanged. In a header only whole `push ... pop`
blocks and pairs go, or pragmas inside a block that stays, so no setting
leaks into the includers' own code. Pragmas other compilers honor too
(`pack`, `once`, ...) are never removed.
"""
from __future__ import annotations

import argparse
import concurrent.futures as cf
import json
import os
import re
import shlex
import signal
import subprocess
import sys
from pathlib import Path

from elftools.elf.elffile import ELFFile

ROOT = Path(__file__).resolve().parents[1]
MAX_JOBS = 3
HEADERS = (".h", ".hpp")

# Sections that change with line numbers only.
LINE_SECTIONS = (".line", ".debug", ".rela.line", ".rela.debug")

_PRAGMA = re.compile(r"^\s*#\s*pragma\s+(\w+)(?:\s+(\w+))?")
# Pragmas other compilers honor too: they state the data layout or the
# program's structure, not CodeWarrior's code generation, so they always stay.
PORTABLE = {"pack", "once", "push_macro", "pop_macro", "weak", "STDC"}
_COMMENT = re.compile(r"^\s*(//|/\*|\*)")
# What a comment says when it explains a pragma (by the pragma's name) rather
# than the code that follows it.
_TOPICS = {
    "pool_data": r"pool|lis/addi|own symbol",
    "opt_common_subs": r"common.sub|\bcse\b|reload",
    "opt_propagation": r"propagation",
    "opt_loop_invariants": r"loop.invariant|hoist",
    "opt_lifetimes": r"lifetime",
    "opt_dead_assignments": r"dead.assign",
    "opt_dead_code": r"dead code",
    "dont_inline": r"inlin",
    "auto_inline": r"inlin",
    "inline_depth": r"inlin",
    "inline_max_size": r"inlin",
    "inline": r"inlin",
    "scheduling": r"schedul",
    "peephole": r"peephole",
    "optimization_level": r"\bO[0-4]\b|optimi",
    "optimize_for_size": r"optimi|size",
    "defer_codegen": r"defer|emitted|\.text order|source order|reverse order|last.(to.)?first",
    "fp_contract": r"fused|contract|madd",
    "force_active": r"force|must keep",
    "dont_reuse_strings": r"reuse",
    "readonly_strings": r"string",
    "use_lmw_stmw": r"lmw|stmw",
    "opt_strength_reduction": r"strength",
    "explicit_zero_data": r"zero|\.bss|\.sbss",
    "bool": r"\bbool",
    "exceptions": r"exception",
}


def _explains(comment: list[str], kinds: set[str]) -> bool:
    text = " ".join(comment)
    for k in kinds:
        if re.search(r"pragma|\b" + re.escape(k) + r"\b|" + _TOPICS.get(k, r"(?!)"), text, re.I):
            return True
    return False


# --- object comparison -------------------------------------------------------

def _sections(path: Path) -> dict[tuple[str, int], tuple]:
    """{(name, n): (header, bytes)}: a name repeats (one `.text` per weak
    function), so each section is keyed by its name and its place among them."""
    with path.open("rb") as fh:
        elf = ELFFile(fh)
        out = {}
        seen: dict[str, int] = {}
        for s in elf.iter_sections():
            n = seen[s.name] = seen.get(s.name, -1) + 1
            if s.name in LINE_SECTIONS or s.name.startswith((".debug", ".rela.debug")):
                continue
            hdr = (s["sh_type"], s["sh_flags"], s["sh_addralign"], s["sh_entsize"],
                   s["sh_size"], s["sh_link"], s["sh_info"])
            data = b"" if s["sh_type"] == "SHT_NOBITS" else s.data()
            out[(s.name, n)] = (hdr, data)
        return out


def same_object(a: Path, b: Path) -> str:
    """'' when `a` and `b` agree outside the line/debug sections, else the
    first section that differs."""
    sa, sb = _sections(a), _sections(b)
    for key in sorted(set(sa) | set(sb)):
        if sa.get(key) != sb.get(key):
            return f"{key[0]} #{key[1]}"
    return ""


# --- compiling ---------------------------------------------------------------

_units: dict[str, str] | None = None


def object_for(src: str) -> str | None:
    """The built object of `src` (objdiff.json's base_path)."""
    global _units
    if _units is None:
        _units = {}
        data = json.loads((ROOT / "objdiff.json").read_text())
        for u in data.get("units", []):
            sp = (u.get("metadata") or {}).get("source_path")
            if sp and u.get("base_path"):
                _units[sp] = u["base_path"]
    return _units.get(src)


_deps: dict[str, set[str]] | None = None


def _tree_path(p: str) -> str:
    """A dependency path relative to the tree: an absolute one may name another
    checkout's copy, so it keeps the part from its first source root on."""
    p = p.strip()
    if not p.startswith("/"):
        return p
    hits = [i for r in ("include/", "src/", "libs/", "middleware/", "build/") for i in [p.find("/" + r)] if i >= 0]
    return p[min(hits) + 1:] if hits else p


def includers(header: str) -> list[str]:
    """The built objects whose ninja deps name `header`."""
    global _deps
    if _deps is None:
        _deps = {}
        out = subprocess.run(["ninja", "-t", "deps"], cwd=ROOT, capture_output=True, text=True).stdout
        cur = None
        for line in out.splitlines():
            if line and not line.startswith(" ") and ":" in line:
                cur = line.split(":")[0]
                _deps[cur] = set()
            elif cur and line.strip():
                _deps[cur].add(_tree_path(line))
    return sorted(o for o, d in _deps.items() if header in d and o.endswith(".o"))


def compile_command(obj: str) -> list[str] | None:
    """The unit's compile command (last line of `ninja -t commands`), without
    the dependency post-processing after `&&`."""
    proc = subprocess.run(["ninja", "-t", "commands", obj], cwd=ROOT, capture_output=True, text=True)
    lines = proc.stdout.strip().splitlines()
    if proc.returncode or not lines:
        return None
    cmd = lines[-1].split(" && ")[0]
    argv = shlex.split(cmd)
    if "-o" not in argv or "-c" not in argv:
        return None
    return argv


def compile_into(argv: list[str], out_dir: Path, src: str | None = None) -> tuple[Path | None, str]:
    """Run `argv` with its `-o` pointed at `out_dir`; the object it wrote
    (named after `src`, by default the source the command compiles)."""
    if src is None:
        src = argv[argv.index("-c") + 1]
    out_dir.mkdir(parents=True, exist_ok=True)
    for f in out_dir.iterdir():
        f.unlink()
    argv = list(argv)
    argv[argv.index("-o") + 1] = str(out_dir)
    proc = subprocess.run(argv, cwd=ROOT, capture_output=True, text=True, errors="replace", timeout=600)
    obj = out_dir / (Path(src).stem + ".o")
    if proc.returncode or not obj.exists():
        return None, (proc.stdout + proc.stderr)[-600:]
    return obj, ""


# --- pragma structure --------------------------------------------------------

class Node:
    """A removable piece: a single pragma line, a `K v` ... `K reset` pair, or
    a `push` ... `pop` block (pop None when it runs to the end of the file)."""

    def __init__(self, kind, lines, children=None):
        self.kind = kind            # "single" | "pair" | "block"
        self.lines = lines          # its own pragma line numbers (push/pop for a block)
        self.children = children or []

    def all_lines(self) -> set[int]:
        out = set(self.lines)
        for c in self.children:
            out |= c.all_lines()
        return out


_COND = re.compile(r"^\s*#\s*(if|ifdef|ifndef|elif|else|endif)\b(.*)")
_MWERKS = re.compile(r"^\s*(__MWERKS__|defined\s*\(?\s*__MWERKS__\s*\)?)\s*(//.*|/\*.*)?$")


def conditional_lines(lines: list[str]) -> set[int]:
    """Lines inside an `#if`/`#else` branch other than the `__MWERKS__` one
    (`#ifdef __MWERKS__`, `#if defined(__MWERKS__)`) or an include guard,
    which the build may not compile."""
    out: set[int] = set()
    stack: list[bool] = []          # whether each open branch is compiled
    for i, text in enumerate(lines):
        m = _COND.match(text)
        if m:
            word, rest = m.group(1), m.group(2)
            if word in ("if", "ifdef"):
                stack.append(bool(_MWERKS.match(rest)))
            elif word == "ifndef":
                name = rest.split()[0] if rest.split() else ""
                nxt = next((t for t in lines[i + 1:] if t.strip()), "")
                stack.append(bool(name) and re.match(r"\s*#\s*define\s+" + re.escape(name) + r"\b", nxt) is not None)
            elif word in ("elif", "else") and stack:
                stack[-1] = False
            elif word == "endif" and stack:
                stack.pop()
            continue
        if not all(stack):
            out.add(i)
    return out


def parse(lines: list[str]) -> list[Node]:
    root: list[Node] = []
    stack: list[tuple[int, list[Node]]] = []      # (push line, children)
    cur = root
    skip = conditional_lines(lines)
    for i, text in enumerate(lines):
        m = _PRAGMA.match(text)
        if not m or i in skip or m.group(1) in PORTABLE:
            continue
        word = m.group(1)
        if word == "push":
            stack.append((i, cur))
            cur = []
        elif word == "pop" and stack:
            push, parent = stack.pop()
            parent.append(Node("block", [push, i], _pair(cur, lines)))
            cur = parent
        else:
            cur.append(Node("single", [i]))
    while stack:
        push, parent = stack.pop()
        parent.append(Node("block", [push], _pair(cur, lines)))
        cur = parent
    return _pair(cur, lines)


def _pair(nodes: list[Node], lines: list[str]) -> list[Node]:
    """Join each `K reset` with the nearest earlier `K <value>` of the same level."""
    out: list[Node] = []
    open_set: dict[str, Node] = {}
    for n in nodes:
        if n.kind == "single":
            m = _PRAGMA.match(lines[n.lines[0]])
            key, val = m.group(1), m.group(2)
            if val == "reset" and key in open_set:
                partner = open_set.pop(key)
                partner.kind = "pair"
                partner.lines = partner.lines + n.lines
                continue
            if val != "reset":
                open_set[key] = n
        out.append(n)
    return out


def render(lines: list[str], drop: set[int]) -> tuple[str, list[str]]:
    """The file without the `drop` lines, the explaining comments directly
    above them, and the blank lines that leaves; also the removed comments."""
    gone = set(drop)
    comments = []
    for i in sorted(drop):
        j = i - 1
        group = []
        while j >= 0 and _COMMENT.match(lines[j]) and j not in gone:
            group.append(j)
            j -= 1
        kinds = set()
        k = i
        while k < len(lines) and k in drop:      # the removed pragmas the comment sits on
            kinds.add(_PRAGMA.match(lines[k]).group(1))
            k += 1
        if group and _explains([lines[k] for k in group], kinds):
            gone |= set(group)
            comments += [lines[k] for k in sorted(group)]
    out: list[str] = []
    after_removal = False
    for i, text in enumerate(lines):
        if i in gone:
            after_removal = True
            continue
        if not text.strip() and after_removal and (not out or not out[-1].strip()):
            continue            # a blank line the removal left doubled (or leading)
        if text.strip():
            after_removal = False
        out.append(text)
    while out and not out[-1].strip():
        out.pop()
    return "\n".join(out) + "\n", comments


# --- per file ----------------------------------------------------------------

class Interrupted(Exception):
    pass


def _on_term(signum, frame):
    raise Interrupted()


def _init_worker():
    signal.signal(signal.SIGTERM, _on_term)


def is_header(src: str) -> bool:
    return Path(src).suffix in HEADERS


def prune_file(src: str, work: str, apply: bool, jobs: int = 1) -> dict:
    """Prune one file: a source against its own unit, a header against every
    unit that includes it (compiled `jobs` at a time)."""
    res = {"src": src, "pragmas": 0, "removed": 0, "kept": 0, "compiles": 0, "units": 0,
           "recipe": "", "error": "", "comments": [], "kinds_removed": {}}
    header = is_header(src)
    path = ROOT / src
    original = path.read_text(errors="surrogateescape")
    lines = original.split("\n")
    if lines and lines[-1] == "":
        lines.pop()
    tree = parse(lines)
    pragma_lines = set()
    for n in tree:
        pragma_lines |= n.all_lines()
    res["pragmas"] = len(pragma_lines)
    if not pragma_lines:
        return res
    objs = includers(src) if header else [o for o in [object_for(src)] if o]
    units = [(o, compile_command(o)) for o in objs]
    res["units"] = len(units)
    if not units or not all(argv for _, argv in units):
        res["error"] = "no includers" if header and not units else "no compile command"
        return res
    out_dir = Path(work) / "obj" / str(os.getpid())
    backup = Path(work) / "backup" / src
    backup.parent.mkdir(parents=True, exist_ok=True)
    backup.write_text(original, errors="surrogateescape")
    final = None

    def compile_all(tag: str, stop_on=None) -> list:
        """Compile every unit into its own directory; [(object, error)].
        `stop_on(i, object)` returning True skips the units not started yet."""
        out: list = [(None, "skipped")] * len(units)
        stop = [False]

        def one(i: int):
            if stop[0]:
                return
            out[i] = compile_into(units[i][1], out_dir.with_name(f"{out_dir.name}-{tag}{i}"))
            if stop_on and stop_on(i, out[i][0]):
                stop[0] = True
        if jobs <= 1 or len(units) == 1:
            for i in range(len(units)):
                one(i)
        else:
            with cf.ThreadPoolExecutor(jobs) as ex:
                list(ex.map(one, range(len(units))))
        res["compiles"] += sum(1 for o in out if o[1] != "skipped")
        return out

    try:
        refs = compile_all("ref")
        bad = [(units[i][0], e) for i, (o, e) in enumerate(refs) if not o]
        if bad:
            res["error"] = f"unchanged source does not compile ({bad[0][0]}): " + bad[0][1]
            return res
        refs = [o for o, _ in refs]
        stale = [o for (o, _), r in zip(units, refs) if not (ROOT / o).exists() or same_object(ROOT / o, r)]
        if not stale:
            res["recipe"] = "identical to the built object" + (f"s ({len(units)} includers)" if header else "")
        else:
            res["recipe"] = (f"differs from the built object ({len(stale)} of {len(units)}, stale build?);"
                             " compared with a fresh compile")

        def same(drop: set[int]) -> bool:
            text, _ = render(lines, drop)
            path.write_text(text, errors="surrogateescape")
            got = compile_all("try", lambda i, o: not o or bool(same_object(refs[i], o)))
            return all(o and not same_object(r, o) for (o, _), r in zip(got, refs))

        drop: set[int] = set()
        if same(set(pragma_lines)):
            drop = set(pragma_lines)
        else:
            def scopes_nothing(c: Node) -> bool:
                """Whether a block's push/pop scopes nothing in `c`: it is gone,
                or it restores its own setting (a whole push/pop, a K/K reset pair)."""
                return c.all_lines() <= drop or c.kind == "pair" or (c.kind == "block" and len(c.lines) == 2)

            def walk(nodes: list[Node], top: bool):
                for n in nodes:
                    if header and top and n.kind == "single":
                        continue        # its setting reaches the includers' own code
                    if same(drop | n.all_lines()):
                        drop.update(n.all_lines())
                    elif n.kind == "block":
                        walk(n.children, False)
                        if all(scopes_nothing(c) for c in n.children) and same(drop | set(n.lines)):
                            drop.update(n.lines)
            walk(tree, True)
        if drop and not same(drop):
            res["error"] = "kept removals do not verify together"
            drop = set()
        if drop:
            final, res["comments"] = render(lines, drop)
            for i in drop:
                m = _PRAGMA.match(lines[i])
                k = m.group(1) if m.group(1) in ("push", "pop") else f"{m.group(1)} {m.group(2) or ''}".strip()
                res["kinds_removed"][k] = res["kinds_removed"].get(k, 0) + 1
        res["removed"] = len(drop)
        res["kept"] = len(pragma_lines) - len(drop)
    except Interrupted:
        res["error"] = "interrupted"
        final = None
    except Exception as e:      # a timeout or a broken object: leave the file as it was
        res["error"] = f"{type(e).__name__}: {e}"[:300]
        final = None
    finally:
        if apply and final is not None:
            path.write_text(final, errors="surrogateescape")
        else:
            path.write_text(original, errors="surrogateescape")
        backup.unlink(missing_ok=True)
    return res


def sources(paths: list[str]) -> list[str]:
    out = []
    for p in paths:
        base = (ROOT / p).resolve()
        files = [base] if base.is_file() else sorted(base.rglob("*"))
        for f in files:
            rel = f.relative_to(ROOT).as_posix()
            if f.suffix in HEADERS:
                if not (base.is_file() or rel.startswith("include/")):
                    continue
            elif f.suffix not in (".c", ".cpp") or rel.startswith("include/"):
                continue
            if re.search(r"^\s*#\s*pragma", f.read_text(errors="replace"), re.M):
                out.append(rel)
    return out


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("paths", nargs="*", default=["src/pso"])
    ap.add_argument("--work", default=os.environ.get("PRUNE_PRAGMAS_WORK"),
                    help="scratch directory outside build/ (or $PRUNE_PRAGMAS_WORK)")
    ap.add_argument("--apply", action="store_true", help="write the kept removals")
    ap.add_argument("-j", "--jobs", type=int, default=MAX_JOBS)
    ap.add_argument("--json", help="write the per-file results here")
    args = ap.parse_args(argv)
    if not args.work:
        ap.error("--work DIR (or $PRUNE_PRAGMAS_WORK) is required")
    work = Path(args.work).resolve()
    if work == ROOT / "build" or (ROOT / "build") in work.parents:
        ap.error("--work must be outside build/")
    left = [p for p in (work / "backup").rglob("*") if p.is_file()] if (work / "backup").exists() else []
    if left:
        print("backups of an interrupted run are left in", work / "backup", "- restore or remove them first")
        return 2
    jobs = max(1, min(MAX_JOBS, args.jobs))
    files = sources(args.paths)
    results = []
    signal.signal(signal.SIGTERM, _on_term)

    def report(r: dict):
        results.append(r)
        note = f"  ! {r['error']}" if r["error"] else ""
        units = f", {r['units']} includers" if is_header(r["src"]) else ""
        print(f"{r['src']}: {r['pragmas']} pragma lines, removed {r['removed']}, kept {r['kept']}"
              f" ({r['compiles']} compiles{units}){note}", flush=True)
        for c in r["comments"]:
            print(f"    comment removed: {c.strip()}")
    with cf.ProcessPoolExecutor(jobs, initializer=_init_worker) as ex:
        futs = {ex.submit(prune_file, f, str(work), args.apply): f for f in files if not is_header(f)}
        try:
            for fut in cf.as_completed(futs):
                report(fut.result())
        except (KeyboardInterrupt, Interrupted):
            for f in futs:
                f.cancel()
            raise
    for f in files:             # one header at a time, its includers `jobs` at a time
        if is_header(f):
            report(prune_file(f, str(work), args.apply, jobs))
    total = sum(r["pragmas"] for r in results)
    removed = sum(r["removed"] for r in results)
    changed = sum(1 for r in results if r["removed"])
    stale = [r["src"] for r in results if r["recipe"].startswith("differs")]
    print(f"{len(results)} files with pragmas: {removed} of {total} pragma lines removable in {changed} files"
          + ("" if args.apply else " (not applied)"))
    if stale:
        print(f"{len(stale)} files compared with a fresh compile (built object differs): " + ", ".join(stale[:10]))
    errors = [r for r in results if r["error"]]
    for r in errors:
        print(f"    {r['src']}: {r['error'][:200]}")
    if args.json:
        Path(args.json).write_text(json.dumps(sorted(results, key=lambda r: r["src"]), indent=1))
    return 1 if errors else 0


if __name__ == "__main__":
    sys.exit(main())
