#!/usr/bin/env python3
"""Check that every inline another unit calls is written SHARED_INLINE (include/types.h).

    tools/shared_inlines.py           # every unit's object in build/GPOE8P/src (exit 1 on any finding)

The objects are those of the build objdiff.json describes (build/GPOE8P unless configure.py was given
--build-dir, --version or --target). Exit 2 if there are none, or binutils are missing or fail on an object.

CodeWarrior emits an inline it does not inline everywhere as a weak copy at the end of its unit,
after __sinit, and the game places some functions there by defining them `inline` in their .cpp
or a helper header. When another unit calls that copy through a plain declaration, the game links,
but another compiler emits an inline only where it is used and not inlined. Then the call has no
definition and the port fails to link (PR #432's actor_rand_int and TPlyJoinLobbyData() did this).
SHARED_INLINE is `inline` for CodeWarrior and nothing elsewhere, so they link to the one definition.

A finding is a function that only weak copies define, that code in another unit calls or takes the
address of (__construct_array's ctor; not an address in a table, which a vtable's emission keeps),
and whose definition in its unit or a header the unit includes, directly or through other headers, is
spelled `inline`.
"""
from __future__ import annotations

import argparse
import functools
import re
from pathlib import Path

from fused_marks import (BINUTILS, BUILD, EXE, READELF, ROOT, ToolError, configured_objects, find_unit, map_objects,
                         reachable_headers, source_lines, tool_output)

NM = BINUTILS / f"powerpc-eabi-nm{EXE}"


def scan(obj: Path) -> tuple[Path, dict[str, str], set[str], set[str]]:
    """(object, {defined symbol: nm type}, symbols its code calls or takes the address of, symbols its data points
    to)."""
    defined = {}
    for line in tool_output([NM, obj]).splitlines():
        parts = line.split()
        if len(parts) == 3 and parts[1] != "U":
            defined[parts[2]] = parts[1]
    called, pointed = set(), set()
    section = ""
    for line in tool_output([READELF, "-rW", obj]).splitlines():
        m = re.match(r"^Relocation section '\.rela(\S*)'", line)
        if m:
            section = m[1]
            continue
        parts = line.split()
        if len(parts) >= 5 and re.fullmatch(r"[0-9a-f]+", parts[0]):
            target = parts[4]
            if section.startswith(".text"):
                called.add(target)
            elif re.match(r"\.s?(data|rodata)", section):
                pointed.add(target)
    return obj, defined, called, pointed


def lengthed(text: str) -> tuple[str, str] | None:
    """The first length-prefixed name of a CW mangling and the rest ("17TPlyJoinLobbyDataFv")."""
    m = re.match(r"(\d+)", text)
    if not m:
        return None
    n = int(m[1])
    return text[m.end():m.end() + n], text[m.end() + n:]


OPERATOR_SPELLINGS = {
    "__dl": r"operator\s+delete",
    "__nw": r"operator\s+new",
    "__dla": r"operator\s+delete\s*\[\s*\]",
    "__nwa": r"operator\s+new\s*\[\s*\]",
    "__as": r"operator\s*=",
    "__eq": r"operator\s*==",
}


def spellings(mangled: str) -> list[str]:
    """Regexes for the declarator of a CW-mangled function: Class::Class, Class::~Class, Class::operator X,
    Class::name or name."""
    for prefix, dtor in (("__ct__", False), ("__dt__", True)):
        if mangled.startswith(prefix):
            parsed = lengthed(mangled[len(prefix):])
            if not parsed:
                return []
            cls = re.escape(parsed[0].split("<")[0])
            return [rf"\b{cls}\s*::\s*{'~' if dtor else ''}{cls}\s*\("]
    for prefix, op in OPERATOR_SPELLINGS.items():
        if mangled.startswith(prefix + "__"):
            rest = mangled[len(prefix) + 2:]
            if rest.startswith("F"):
                return [rf"\b{op}\s*\("]
            parsed = lengthed(rest)
            if not parsed:
                return []
            cls = re.escape(parsed[0].split("<")[0])
            return [rf"\b{cls}\s*::\s*{op}\s*\("]
    m = re.match(r"^(\w+?)__(\d.*|F.*)$", mangled)
    if not m:
        return []
    name = re.escape(m[1])
    if m[2].startswith("F"):
        return [rf"(?<![:\w]){name}\s*\("]
    parsed = lengthed(m[2])
    if not parsed:
        return []
    return [rf"\b{re.escape(parsed[0].split('<')[0])}\s*::\s*{name}\s*\("]


@functools.cache
def text_of(path: Path) -> str:
    return "\n".join(source_lines(path))


def inline_definition(unit: Path, mangled: str) -> str | None:
    """"file:line" of a definition of mangled spelled with `inline` (not SHARED_INLINE) in unit or a header it
    includes, directly or through other headers, or None."""
    for path in (unit, *reachable_headers(unit)):
        text = text_of(path)
        for pattern in spellings(mangled):
            for m in re.finditer(pattern, text):
                start = text.rfind("\n", 0, m.start()) + 1
                head = text[start:m.start()]
                if re.search(r"\binline\b", head) and not re.search(r"\bSHARED_INLINE\b", head):
                    tail = text[m.end():m.end() + 400]
                    if re.match(r"[^;{]*\{", tail):
                        line = text.count("\n", 0, m.start()) + 1
                        return f"{path.relative_to(ROOT) if path.is_relative_to(ROOT) else path}:{line}"
    return None


def find(scans: list[tuple[Path, dict[str, str], set[str], set[str]]], unit_of=find_unit) -> list[str]:
    """One line per inline that an object of scans calls without holding a copy; unit_of gives an object's source."""
    strong, weak, pointed = set(), {}, set()
    for obj, defined, _, data in scans:
        pointed |= data
        for sym, kind in defined.items():
            if kind == "W":
                weak.setdefault(sym, []).append(obj)
            elif kind in "TDBRSG":
                strong.add(sym)
    findings = []
    for obj, defined, called, _ in scans:
        for sym in sorted(called - set(defined)):
            if sym not in weak or sym in strong or sym in pointed:
                continue
            for owner in weak[sym]:
                unit = unit_of(owner)
                where = unit and inline_definition(unit, sym)
                if where:
                    findings.append(f"{where}: {sym} is called from {name_of(obj)}")
    return sorted(set(findings))


def name_of(obj: Path) -> str:
    return str(obj.relative_to(BUILD / "src") if obj.is_relative_to(BUILD / "src") else obj)


def weak_count(scans: list[tuple[Path, dict[str, str], set[str], set[str]]]) -> int:
    return len({sym for _, defined, _, _ in scans for sym, kind in defined.items() if kind == "W"})


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.parse_args()
    for tool in (NM, READELF):
        if not tool.exists():
            parser.exit(2, f"missing {tool}: run `python configure.py && ninja` first\n")
    objects = configured_objects()
    if not objects:
        parser.exit(2, f"no objects under {BUILD / 'src'}: run `ninja` first\n")
    try:
        scans = map_objects(scan, objects)
    except ToolError as e:
        parser.exit(2, f"{e}\n")
    findings = find(scans, find_unit)
    for line in findings:
        print(line)
    print(f"{len(objects)} objects, {weak_count(scans)} weak-only functions, {len(findings)} inline(s) called from "
          "another unit")
    if findings:
        print("Spell each of these SHARED_INLINE (include/types.h) instead of inline: CodeWarrior still places it "
              "after __sinit, and other compilers emit the definition the other unit calls.")
    return 1 if findings else 0


if __name__ == "__main__":
    raise SystemExit(main())
