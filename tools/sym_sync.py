#!/usr/bin/env python3
"""Keep symbols.txt's data objects and function names in step with the source.

    tools/sym_sync.py            # list the entries that disagree (exit 1 if any)
    tools/sym_sync.py --write    # rewrite them in symbols.txt

The linked ELF (build/GPOE8P/psov3.elf) holds every object under the name and
size the source gives it. A symbols.txt object entry disagrees when:
- rename: the source names the object at its address differently, e.g.
  `lbl_804366F8` where the source defines `volopt_shot_forward`, or an old
  name a rename did not carry into symbols.txt;
- span: its size covers other named source objects, so tools that read
  symbols.txt see one object where the source has several.
A function entry disagrees when the source names the function at its address
differently, after a rename or a signature change that changes the mangled name.
A config.yml `force_active` entry is unused when no global symbol has its
name: the linker warns and ignores it, usually after a rename.

--write renames the entry (keeping its flags) here and in config.yml's
symbol lists and `extract` entries, cuts its size to the source object's
size, adds an entry for each source object it covered, and drops unused
force_active entries. Names that differ only in a compiler number
(`tbl$101`/`tbl$105`) or that the compiler made up (`@101`) are left alone.
Function entries are renamed the same way; their sizes are not touched.
--write refuses to run unless the built DOL matches build.sha1: a link that
does not rebuild the original puts names at the wrong addresses. Rebuild, then check `ninja` and `tools/link_units.py check` stay green.
"""
from __future__ import annotations

import argparse
import bisect
import hashlib
import re
import sys
from collections import defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from extract_config import extract_entries   # noqa: E402  (tools/, next to this file)


ROOT = Path(__file__).resolve().parent.parent
SYMBOLS = ROOT / "config/GPOE8P/psov3/symbols.txt"
CONFIG = ROOT / "config/GPOE8P/psov3/config.yml"
ELF = ROOT / "build/GPOE8P/psov3.elf"
CHECKSUM = ROOT / "config/GPOE8P/psov3/build.sha1"
LINE = re.compile(r"^(\S+) = (\.?\w+):0x([0-9A-Fa-f]+); // (.*)$")


def base(name: str) -> str:
    return name.split("$", 1)[0]


def made_up(name: str) -> bool:
    return name.startswith("@") or name.startswith("...")


def elf_symbols(path: Path) -> tuple[dict[int, list[tuple[str, int, str, bool]]], set[str],
                                     dict[int, list[tuple[str, int, str, bool]]]]:
    """address -> [(name, size, section, local)] for every sized object in a BE ELF32 file,
    the names of its defined global and weak symbols, and the same map for its functions."""
    b = path.read_bytes()
    be = lambda o, n=4: int.from_bytes(b[o:o + n], "big")
    shoff, shentsize, shnum, shstrndx = be(0x20), be(0x2E, 2), be(0x30, 2), be(0x32, 2)
    hdrs = []
    for i in range(shnum):
        o = shoff + i * shentsize
        hdrs.append((be(o), be(o + 4), be(o + 16), be(o + 20), be(o + 24)))  # name, type, off, size, link
    names_at = hdrs[shstrndx][2]
    cstr = lambda o: b[o:b.index(b"\0", o)].decode()
    secs = [cstr(names_at + h[0]) for h in hdrs]
    out: dict[int, list] = defaultdict(list)
    funcs: dict[int, list] = defaultdict(list)
    globals_: set[str] = set()
    for _, typ, off, size, link in hdrs:
        if typ != 2:  # SHT_SYMTAB
            continue
        strtab = hdrs[link][2]
        for o in range(off, off + size, 16):
            name_off, value, st_size, info, shndx = be(o), be(o + 4), be(o + 8), b[o + 12], be(o + 14, 2)
            if not name_off or shndx == 0:
                continue
            if info >> 4 in (1, 2):  # STB_GLOBAL, STB_WEAK
                globals_.add(cstr(strtab + name_off))
            if info & 0xF not in (1, 2) or not st_size or shndx >= 0xFF00:  # STT_OBJECT, STT_FUNC
                continue
            (out if info & 0xF == 1 else funcs)[value].append(
                (cstr(strtab + name_off), st_size, secs[shndx], info >> 4 == 0))
    return out, globals_, funcs


def source_name(here: list[tuple[str, int, str, bool]]) -> tuple[str, int, str, bool] | None:
    """The one named source object at an address, or None."""
    named = [o for o in here if not made_up(o[0])]
    return named[0] if len(named) == 1 else None


def plan(lines: list[str], objs: dict[int, list], funcs: dict[int, list]):
    entries = []
    for i, l in enumerate(lines):
        m = LINE.match(l)
        if m:
            entries.append((i, m[1], m[2], int(m[3], 16), m[4]))
    at = {(s, a) for _, _, s, a, _ in entries}
    addrs = sorted(objs)
    renames: dict[int, str] = {}
    resizes: dict[int, int] = {}
    adds: list[tuple[str, int, str]] = []
    notes = []
    for i, name, sec, addr, rest in entries:
        if rest.startswith("type:function"):
            src = source_name([f for f in funcs.get(addr, []) if f[2] == sec])
            if src and base(src[0]) != base(name) and not made_up(name):
                renames[i] = src[0]
                notes.append(f"rename {name} -> {src[0]} ({sec}:0x{addr:08X})")
            continue
        if not rest.startswith("type:object"):
            continue
        here = [o for o in objs.get(addr, []) if o[2] == sec]
        src = source_name(here)
        if src and base(src[0]) != base(name) and not made_up(name):
            renames[i] = src[0]
            notes.append(f"rename {name} -> {src[0]} ({sec}:0x{addr:08X})")
        m = re.search(r"size:0x([0-9A-Fa-f]+)", rest)
        size = int(m[1], 16) if m else 0
        if not size:
            continue
        lo = bisect.bisect_right(addrs, addr)
        hi = bisect.bisect_left(addrs, addr + size)
        inner = [(a, o) for a in addrs[lo:hi] for o in objs[a] if o[2] == sec]
        if not any(not made_up(o[0]) for _, o in inner):
            continue
        own = src or (here[0] if len(here) == 1 else None)
        new_size = own[1] if own else inner[0][0] - addr
        resizes[i] = new_size
        covered = ", ".join(o[0] for _, o in inner if not made_up(o[0]))
        notes.append(f"span   {renames.get(i, name)} 0x{size:X} -> 0x{new_size:X}, covered {covered}")
        seen = set()
        for a, o in inner:
            if (sec, a) in at or a in seen:
                continue
            pick = source_name([x for x in objs[a] if x[2] == sec]) or o
            seen.add(a)
            scope = " scope:local" if pick[3] else ""
            adds.append((sec, a, f"{pick[0]} = {sec}:0x{a:08X}; // type:object size:0x{pick[1]:X}{scope}"))
    return entries, renames, resizes, adds, notes


def apply(lines, entries, renames, resizes, adds):
    out = list(lines)
    for i, new in renames.items():
        out[i] = re.sub(r"^\S+", lambda _: new, out[i], count=1)
    for i, size in resizes.items():
        out[i] = re.sub(r"size:0x[0-9A-Fa-f]+", f"size:0x{size:X}", out[i], count=1)
    after = defaultdict(list)
    for sec, a, text in sorted(adds, key=lambda x: x[1]):
        prev = max(i for i, _, s, ea, _ in entries if s == sec and ea < a)
        after[prev].append(text)
    final = []
    for i, l in enumerate(out):
        final.append(l)
        final.extend(after.get(i, []))
    return final


def elf_not_exact() -> str | None:
    """Why the ELF can't be trusted for --write, or None when its DOL matches build.sha1."""
    want, path = CHECKSUM.read_text().split()[:2]
    dol = ROOT / path
    if not dol.exists():
        return f"{path} is missing"
    if dol.stat().st_mtime < ELF.stat().st_mtime:
        return f"{path} is older than {ELF.relative_to(ROOT)}"
    if hashlib.sha1(dol.read_bytes()).hexdigest() != want:
        return f"{path} does not match {CHECKSUM.relative_to(ROOT)}"
    return None


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--write", action="store_true")
    args = ap.parse_args()
    if not ELF.exists():
        print(f"{ELF.relative_to(ROOT)} is missing: run ninja first", file=sys.stderr)
        return 2
    if args.write and (why := elf_not_exact()):
        print(f"not writing: {why}; a link that does not rebuild the original DOL has the wrong addresses",
              file=sys.stderr)
        return 2
    lines = SYMBOLS.read_text().split("\n")
    objs, globals_, funcs = elf_symbols(ELF)
    entries, renames, resizes, adds, notes = plan(lines, objs, funcs)
    old = {name: renames[i] for i, name, _, _, _ in entries if i in renames}
    config = CONFIG.read_text().split("\n")
    unused = set()
    try:
        symbol_lines = {e["symbol"][0] for e in extract_entries("\n".join(config)) if "symbol" in e}
    except ValueError as err:
        sys.exit(f"{CONFIG}: {err}")
    in_block = False
    for i, l in enumerate(config):
        if l.startswith("force_active:"):
            in_block = True
            continue
        e = re.fullmatch(r"(\s*(?:-\s+)?symbol:\s+)(\S+)(\s*(?:#.*)?)", l) if i in symbol_lines else None
        if e and e[2].strip("\"'") in old:
            quote = e[2][0] if e[2][0] in "\"'" else ""
            config[i] = l = e[1] + quote + old[e[2].strip("\"'")] + quote + e[3]
        m = re.fullmatch(r"(\s*-\s+)(\S+)\s*", l)
        if m and m[2].strip('"') in old:
            config[i] = l = m[1] + old[m[2].strip('"')]
            m = re.fullmatch(r"(\s*-\s+)(\S+)\s*", l)
        if in_block and not m and not l.startswith((" ", "\t", "#")):
            in_block = False
        if in_block and m and m[2].strip('"') not in globals_:
            unused.add(i)
            notes.append(f"unused force_active {m[2].strip(chr(34))}")
    for n in notes:
        print(n)
    print(f"{len(renames)} rename(s), {len(resizes)} span(s), {len(adds)} new entr(ies), "
          f"{len(unused)} unused force_active entr(ies)")
    if not args.write:
        return 1 if notes else 0
    SYMBOLS.write_text("\n".join(apply(lines, entries, renames, resizes, adds)))
    CONFIG.write_text("\n".join(l for i, l in enumerate(config) if i not in unused))
    return 0


if __name__ == "__main__":
    sys.exit(main())
