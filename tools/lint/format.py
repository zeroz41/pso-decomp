#!/usr/bin/env python3
"""Format game code with tools/lint/clang-format.yml, or check that it is formatted.

    python3 tools/lint/format.py              # format every game source and header in place
    python3 tools/lint/format.py --check      # list (and diff) the files that are not formatted; exit 1 if any
    python3 tools/lint/format.py [--check] FILE...  # only these files (those outside game code are skipped)
    python3 tools/lint/format.py --check --json format.json   # CI: also write the result for the PR comment

Game code is src/pso, include/pso and the top-level headers include/*.h; library and SDK code keep their own layout.
It needs clang-format 19.1.7 exactly, because every release formats a little differently:
`pip install clang-format==19.1.7` (any platform), or point --clang-format / $CLANG_FORMAT at that binary.

The style only changes layout (whitespace, line breaks, comments, long string literals split into adjacent ones, and
nested template closers written `> >`), not what the code means; check a formatted change with tools/check_pr.py.
A table that reads better laid out by hand goes between `// clang-format off` and `// clang-format on`.
"""
import argparse
import difflib
import json
import os
import re
import shutil
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
STYLE = os.path.join(ROOT, "tools", "lint", "clang-format.yml")
VERSION = "19.1.7"
SUFFIXES = (".c", ".cpp", ".h", ".hpp")
DIFF_LINES = 40  # diff lines printed per file with --check
BATCH = 40  # files per clang-format process


def game_file(rel):
    """Whether a path relative to the repository root is game code."""
    rel = rel.replace(os.sep, "/")
    if not rel.endswith(SUFFIXES):
        return False
    if rel.startswith(("src/pso/", "include/pso/")):
        return True
    return rel.startswith("include/") and rel.count("/") == 1


def game_files(root=ROOT):
    """Every tracked game source and header of the checkout at root (every one on disk outside a git checkout)."""
    try:
        r = subprocess.run(["git", "-C", root, "ls-files", "-z", "--", "src/pso", "include"], capture_output=True)
    except OSError:
        r = None
    if r is not None and r.returncode == 0:
        found = r.stdout.decode("utf-8", errors="surrogateescape").split("\0")
    else:
        found = []
        for top in ("src/pso", "include"):
            for parent, _, names in os.walk(os.path.join(root, top)):
                found += [os.path.relpath(os.path.join(parent, n), root).replace(os.sep, "/") for n in names]
    return sorted(rel for rel in found if rel and game_file(rel) and os.path.isfile(os.path.join(root, rel)))


def find_clang_format(given):
    path = given or os.environ.get("CLANG_FORMAT") or shutil.which("clang-format")
    if not path:
        return None, "clang-format not found"
    try:
        out = subprocess.run([path, "--version"], capture_output=True, text=True).stdout
    except OSError as e:
        return None, f"{path}: {e}"
    if not re.search(rf"\bversion {re.escape(VERSION)}(?![\w.])", out):
        return None, f"{path} is {(out.strip().splitlines() or ['not clang-format'])[0]}"
    return path, ""


def changes(clang_format, batch, root=ROOT):
    """(files clang-format would change, errors) for one batch of files under root."""
    r = subprocess.run([clang_format, f"--style=file:{STYLE}", "--output-replacements-xml", *batch], cwd=root,
                       capture_output=True)
    if r.returncode != 0:
        return [], [f"{' '.join(batch)}: {r.stderr.decode(errors='replace').strip() or f'exit {r.returncode}'}"]
    reports = r.stdout.decode("utf-8", errors="replace").split("<?xml")[1:]
    if len(reports) != len(batch):
        return [], [f"{' '.join(batch)}: clang-format gave {len(reports)} reports for {len(batch)} files"]
    # incomplete_format='true' is not a failure: clang-format formats what it can parse (include/types.h's
    # `#define AT_ADDRESS(addr) : (addr)` is such a line), and a second run proposes nothing for the rest.
    return [rel for rel, xml in zip(batch, reports) if "<replacement " in xml], []


def format_files(clang_format, files, check=False, root=ROOT):
    """(files that are not formatted, errors); formats them in place unless check."""
    unformatted, failed = [], []
    with ThreadPoolExecutor(max_workers=os.cpu_count() or 4) as pool:
        batches = [files[n:n + BATCH] for n in range(0, len(files), BATCH)]
        for found, errors in pool.map(lambda batch: changes(clang_format, batch, root), batches):
            unformatted += found
            failed += errors
        if not check:
            batches = [unformatted[n:n + BATCH] for n in range(0, len(unformatted), BATCH)]
            for r in pool.map(lambda batch: subprocess.run([clang_format, f"--style=file:{STYLE}", "-i", *batch],
                                                           cwd=root, capture_output=True), batches):
                if r.returncode != 0:
                    failed.append(r.stderr.decode(errors="replace").strip() or f"exit {r.returncode}")
    return unformatted, failed


def diff(clang_format, rel):
    with open(os.path.join(ROOT, rel), "rb") as f:
        before = f.read()
    r = subprocess.run([clang_format, f"--style=file:{STYLE}", f"--assume-filename={rel}"], input=before,
                       capture_output=True)
    lines = list(difflib.unified_diff(before.decode("utf-8", errors="replace").splitlines(),
                                      r.stdout.decode("utf-8", errors="replace").splitlines(),
                                      f"a/{rel}", f"b/{rel}", lineterm=""))
    if len(lines) > DIFF_LINES:
        lines = lines[:DIFF_LINES] + [f"... {len(lines) - DIFF_LINES} more diff lines"]
    return "\n".join(lines)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("files", nargs="*", help="only these files (default: all game code)")
    ap.add_argument("--check", action="store_true", help="change nothing; list the files that are not formatted")
    ap.add_argument("--clang-format", help=f"the clang-format {VERSION} binary (default: $CLANG_FORMAT, then PATH)")
    ap.add_argument("--json", metavar="PATH", help="also write the result to PATH (with --check)")
    ap.add_argument("--required-version", action="store_true", help=f"print {VERSION} and exit")
    args = ap.parse_args()
    if args.json and not args.check:
        ap.error("--json needs --check")
    if args.required_version:
        print(VERSION)
        return 0

    clang_format, why = find_clang_format(args.clang_format)
    if clang_format is None:
        print(f"{why}: this style needs clang-format {VERSION} (pip install clang-format=={VERSION})",
              file=sys.stderr)
        return 2

    if args.files:
        files = []
        for path in args.files:
            try:
                rel = os.path.relpath(os.path.abspath(path), ROOT)
            except ValueError:  # another drive (Windows): not in this checkout
                continue
            if game_file(rel) and os.path.isfile(os.path.join(ROOT, rel)):
                files.append(rel.replace(os.sep, "/"))
    else:
        files = game_files()

    unformatted, failed = format_files(clang_format, files, check=args.check)
    if args.check:
        with ThreadPoolExecutor(max_workers=os.cpu_count() or 4) as pool:
            for text in pool.map(lambda rel: diff(clang_format, rel), unformatted[:20]):
                print(text)
        if len(unformatted) > 20:
            print(f"... diffs of {len(unformatted) - 20} more files left out")

    for line in failed:
        print(f"clang-format failed on {line}", file=sys.stderr)
    if args.check:
        for rel in unformatted:
            print(f"not formatted: {rel}", file=sys.stderr)
        print(f"{len(unformatted)} of {len(files)} files not formatted"
              + ("; run python3 tools/lint/format.py" if unformatted else ""), file=sys.stderr)
    else:
        print(f"formatted {len(unformatted)} of {len(files)} files", file=sys.stderr)
    if args.json:
        os.makedirs(os.path.dirname(os.path.abspath(args.json)), exist_ok=True)
        with open(args.json, "w", encoding="utf-8") as out:
            json.dump({"version": VERSION, "files": len(files), "unformatted": unformatted, "failed": failed}, out,
                      indent=1)
            out.write("\n")
    if failed:
        return 2
    return 1 if args.check and unformatted else 0


if __name__ == "__main__":
    sys.exit(main())
