#!/usr/bin/env python3
"""Check a change before sending it: the checks a pull request has to pass.

On the commit your change starts from:
  python configure.py && ninja && ninja baseline
Then, with your change in place:
  python tools/check_pr.py

It runs, in order:
  1. ninja: rebuilds everything and checks PsoV3.dol against the original's SHA-1.
  2. report_delta.py --check against build/GPOE8P/baseline.json: no match, linked
     function or data range may be lost, compared by original address.
  3. link_units.py check: every unit in linked_units.txt still links from source.
  4. sym_sync.py: symbols.txt names and sizes each data object and names each
     function the way the source does, and every force_active entry names a
     symbol. Fix it with `sym_sync.py --write`.
  5. fused_marks.py: every fused multiply-add in the built objects is written in its
     source, as an intrinsic or a FUSED_ macro (include/fused.h).
  6. shared_inlines.py: an inline whose weak copy another unit calls is written
     SHARED_INLINE (include/types.h), so other compilers emit it too.
  7. link_units.py scan: lists units that now match completely but are not linked
     yet. That is not a failure; link them with `link_units.py scan --write`.

With --json PATH it also writes the result of each check and the report delta to PATH,
which CI turns into the pull request comment.
"""
from __future__ import annotations

import argparse
import json
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
BASELINE = ROOT / "build/GPOE8P/baseline.json"
REPORT = ROOT / "build/GPOE8P/report.json"
# fused_marks.py and shared_inlines.py exit 2 when they cannot read the built objects
OBJECTS_UNREADABLE = ("the built objects could not be read: none were found, binutils are missing, or a binutils "
                      "tool failed on an object (see the output above); rebuild with `ninja`, check "
                      "configure.py's --binutils, or remove unreadable leftover objects")
TOOL_CRASHED = "the check tool crashed or could not start (see the output above)"


def tool_reason(code: int, out: str, finding: str) -> str:
    """check_pr's reason for a failed fused_marks.py or shared_inlines.py run."""
    if code not in (0, 1, 2) or "Traceback (most recent call last)" in out or "can't open file" in out:
        return TOOL_CRASHED
    return OBJECTS_UNREADABLE if code == 2 else finding


def run_code(title: str, command: list[str]) -> tuple[int, str]:
    print(f"== {title}", flush=True)
    result = subprocess.run(command, cwd=ROOT, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
    return result.returncode, result.stdout


def run(title: str, command: list[str]) -> tuple[bool, str]:
    code, out = run_code(title, command)
    return code == 0, out


def check(name: str, ok: bool | None, output: str = "", reason: str = "") -> dict:
    return {"name": name, "ok": ok, "reason": reason, "output": "\n".join(output.strip().splitlines()[-40:])}


def write_json(path: Path | None, checks: list[dict], delta: dict | None) -> None:
    if path is None:
        return
    passed = all(c["ok"] is not False for c in checks)
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps({"result": "pass" if passed else "fail", "checks": checks, "delta": delta}, indent=2))


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--baseline", type=Path, default=BASELINE)
    parser.add_argument("--no-build", action="store_true", help="use the current build instead of running ninja")
    parser.add_argument("--json", type=Path, metavar="PATH", help="also write the results to PATH as JSON")
    args = parser.parse_args()
    if not args.baseline.exists():
        parser.exit(2, f"missing {args.baseline}: run `ninja baseline` on the commit your change starts from\n")

    python = sys.executable
    failed = []
    checks = []
    if not args.no_build:
        ok, out = run("ninja", ["ninja"])
        lines = out.strip().splitlines()
        print("\n".join(lines[-15:] if not ok else [l for l in lines if l.endswith(": OK")]))
        if not ok:
            reason = "the build failed or PsoV3.dol does not match the original"
            print(f"FAIL: {reason}")
            write_json(args.json, [check("build", False, "\n".join(lines[-15:]), reason),
                                   check("report_delta", None), check("link_units", None),
                                   check("sym_sync", None), check("fused_marks", None),
                                   check("shared_inlines", None)], None)
            return 1
        checks.append(check("build", True, "\n".join(l for l in lines if l.endswith(": OK"))))

    ok, out = run("report_delta.py --check", [python, "tools/report_delta.py", str(args.baseline), str(REPORT),
                                               "--check"])
    print(out.rstrip())
    reason = "something that matched, linked or was covered before is lost"
    if not ok:
        failed.append(f"report_delta.py: {reason}")
    checks.append(check("report_delta", ok, out, "" if ok else reason))
    delta = None
    if args.json:
        result = subprocess.run([python, "tools/report_delta.py", str(args.baseline), str(REPORT), "--json"],
                                cwd=ROOT, stdout=subprocess.PIPE, text=True)
        if result.returncode == 0:
            delta = json.loads(result.stdout)

    ok, out = run("link_units.py check", [python, "tools/link_units.py", "check"])
    print(out.rstrip())
    reason = ("a linked unit no longer links from source; "
              "see linked_units_blocked.json after `link_units.py scan`")
    if not ok:
        failed.append(f"link_units.py check: {reason}")
    checks.append(check("link_units", ok, out, "" if ok else reason))

    ok, out = run("sym_sync.py", [python, "tools/sym_sync.py"])
    print(out.rstrip())
    reason = ("symbols.txt names or sizes a data object, or names a function, differently from the source, or a "
              "force_active entry names nothing; run `tools/sym_sync.py --write`")
    if not ok:
        failed.append(f"sym_sync.py: {reason}")
    checks.append(check("sym_sync", ok, out, "" if ok else reason))

    code, out = run_code("fused_marks.py", [python, "tools/fused_marks.py"])
    ok = code == 0
    print(out.rstrip())
    reason = tool_reason(code, out, "a fused multiply-add is not written in its source; spell it with an intrinsic "
                                    "or a FUSED_ macro (include/fused.h)")
    if not ok:
        failed.append(f"fused_marks.py: {reason}")
    checks.append(check("fused_marks", ok, out, "" if ok else reason))

    code, out = run_code("shared_inlines.py", [python, "tools/shared_inlines.py"])
    ok = code == 0
    print(out.rstrip())
    reason = tool_reason(code, out, "another unit calls an inline's weak copy; spell that inline SHARED_INLINE "
                                    "(include/types.h)")
    if not ok:
        failed.append(f"shared_inlines.py: {reason}")
    checks.append(check("shared_inlines", ok, out, "" if ok else reason))

    _, out = run("link_units.py scan", [python, "tools/link_units.py", "scan"])
    print(out.rstrip())
    write_json(args.json, checks, delta)

    if failed:
        for reason in failed:
            print(f"FAIL: {reason}")
        return 1
    print("PASS")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
