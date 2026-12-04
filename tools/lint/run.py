#!/usr/bin/env python3
"""Source and config lint for the decomp: report-only checks that never edit a file.

    python3 tools/lint/run.py                      # every rule, every version under config/
    python3 tools/lint/run.py --rule force_active  # one rule
    python3 tools/lint/run.py --base origin/master # only new findings; exit 1 if any, 2 if BASE or git is missing
    python3 tools/lint/run.py --list               # the rules

A finding never proves that a fix is safe: a change that looks harmless can still move the DOL or stop a unit
linking. Fix findings in normal commits checked with tools/check_pr.py.
"""
import argparse
import os
import signal
import subprocess
import sys
from collections import Counter

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import rules  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))


class Tree:
    """Files of the working tree, or of a commit when ref is given."""

    def __init__(self, ref=None):
        self.ref = ref

    def read(self, path):
        if self.ref is None:
            full = os.path.join(ROOT, path)
            try:
                with open(full, encoding="utf-8", errors="replace") as f:
                    return f.read()
            except OSError:  # missing, a directory, unreadable
                return None
        spec = f"{self.ref}:{path}"
        t = subprocess.run(["git", "-C", ROOT, "cat-file", "-t", spec], capture_output=True)
        if t.returncode != 0 or t.stdout.strip() != b"blob":
            return None  # missing, or a directory
        r = subprocess.run(["git", "-C", ROOT, "cat-file", "blob", spec], capture_output=True)
        if r.returncode != 0:
            return None
        return r.stdout.decode("utf-8", errors="replace")

    def listdir(self, path):
        if self.ref is None:
            full = os.path.join(ROOT, path)
            try:
                return sorted(os.listdir(full))
            except OSError:
                return []
        r = subprocess.run(["git", "-C", ROOT, "ls-tree", "-z", "--name-only", f"{self.ref}:{path}"],
                           capture_output=True)
        if r.returncode != 0:
            return []
        return [n for n in r.stdout.decode("utf-8", errors="replace").split("\0") if n]

    def versions(self):
        """Every directory under config/ (one per game version)."""
        return [v for v in self.listdir("config") if self.listdir(f"config/{v}")]


def run(tree, names):
    out = []
    for name in names:
        out.extend(rules.RULES[name].check(tree))
    return out


def main():
    if hasattr(signal, "SIGPIPE"):  # not on Windows
        signal.signal(signal.SIGPIPE, signal.SIG_DFL)  # quiet when piped into head
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--rule", action="append", choices=sorted(rules.RULES), help="run only this rule (repeatable)")
    ap.add_argument("--base", help="report only findings not present at this commit; exit 1 if there are any")
    ap.add_argument("--list", action="store_true", help="list the rules and exit")
    ap.add_argument("--quiet", action="store_true", help="print only the per-rule counts")
    args = ap.parse_args()

    if args.list:
        for name in sorted(rules.RULES):
            print(f"{name}: {rules.RULES[name].SUMMARY}")
        return 0

    names = sorted(set(args.rule or rules.RULES))
    if args.base:
        try:
            r = subprocess.run(["git", "-C", ROOT, "rev-parse", "--verify", "--quiet", f"{args.base}^{{commit}}"],
                               capture_output=True)
        except OSError as e:
            print(f"--base needs git: {e}", file=sys.stderr)
            return 2
        if r.returncode != 0:
            err = r.stderr.decode(errors="replace").strip()
            print(f"--base {args.base}: not a commit" + (f" ({err})" if err else ""), file=sys.stderr)
            return 2
    findings = run(Tree(), names)
    if args.base:
        # Compare counts per key, so a second copy of a finding the base already has is still new.
        old = Counter(f.key() for f in run(Tree(args.base), names))
        new = []
        for f in findings:
            if old[f.key()] > 0:
                old[f.key()] -= 1
            else:
                new.append(f)
        findings = new

    counts = {}
    for f in findings:
        counts[f.rule] = counts.get(f.rule, 0) + 1
        if not args.quiet:
            print(f)
    label = f"new since {args.base}" if args.base else "findings"
    for name in names:
        print(f"lint {name}: {counts.get(name, 0)} {label}", file=sys.stderr)
    return 1 if (args.base and findings) else 0


if __name__ == "__main__":
    sys.exit(main())
