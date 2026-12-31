#!/usr/bin/env python3
"""Write the copy of a compiled object that the progress report compares.

The split objects the report compares against are cut out of the linked game, so they hold only
what the linker kept. A compiled object can start a data section with weak objects that nothing
refers to: the function-local `static const` values of a header inline, which the compiler writes
into every file that sees the inline and which the linker drops from all of them. objdiff pairs
unnamed data by position, so those leading bytes would shift every later byte of the section and
every pointer into it.

A compiled object can also hold a literal (a float, double or string the compiler named `@N`) whose
only users are weak functions that the linker drops from this object because the game keeps another
file's copy. The linker drops such a literal with them and moves the objects behind it up.

A compiled object can hold the weak vtable of a class whose vtable the game keeps in another file; the
linker drops this copy too (without_dropped_vtables says when it goes).

This tool removes those three kinds of bytes and nothing else. A leading weak object goes only if all of
these hold:
  - it is a weak data object in a loaded, initialised data section;
  - no relocation of a loaded section of the object refers to it;
  - the linked game has no symbol of that name (symbols.txt);
  - it and the others removed with it are the first bytes of the section, with nothing else
    inside them, and their size is a multiple of the section's alignment.
A literal goes only if all of these hold (this part needs the unit's target object, cut out of the game):
  - it is a local object named `@N` in a loaded, initialised data section, with no relocation inside it;
  - at least one relocation refers to it, and every relocation of a loaded section that does lies inside
    a weak function which the target object does not have and which the game has under that name
    (symbols.txt): a copy the linker drops. A use by any kept function or by data keeps the literal;
  - every byte of its section belongs to exactly one symbol or is zero padding, so that the objects
    behind it can be moved up by its size. (A double that would lose its 8-byte alignment that way is
    a case not measured in the game: such a section is left as compiled.)
Every byte the linker kept is still compared: a wrong byte anywhere else in the section, a literal
that a kept function uses, kept objects in another order, or a weak object that the linker did keep,
shows in the report as before. The object that is linked is never touched; this copy is read by
objdiff and by link_units.py's layout checks only.

  linker_view.py IN.o OUT.o SYMBOLS.txt [TARGET.o]
  linker_view.py --project objdiff.json SYMBOLS.txt OUTDIR
The second form is the one the build runs before the report: it writes OUTDIR/objdiff.json, a copy of
the project in which each unit that had such bytes names its view (OUTDIR/obj/...) as the base object.
An object this tool cannot take apart is compared as compiled, with a warning.
"""
from __future__ import annotations

import json
import os
import struct
import sys
from pathlib import Path

SHT_SYMTAB, SHT_RELA, SHT_PROGBITS = 2, 4, 1
SHF_ALLOC, SHF_EXECINSTR = 2, 4
STB_LOCAL, STB_WEAK, STT_OBJECT, STT_FUNC, STT_SECTION = 0, 2, 1, 2, 3
SHDR = ">IIIIIIIIII"
SYM = ">IIIBBH"
RELA = ">IIi"


class Refused(Exception):
    pass


def linked_names(symbols_txt: Path) -> set:
    names = set()
    for line in symbols_txt.read_text(encoding="utf-8").splitlines():
        head = line.split(" = ", 1)
        if len(head) == 2:
            names.add(head[0].strip())
    return names


def linker_view(data: bytes, linked: set) -> tuple[bytes, list]:
    """The object without its leading unlinked weak data, and (section, name, size) of what went."""
    b = bytearray(data)
    if b[:4] != b"\x7fELF" or b[4] != 1 or b[5] != 2:
        raise Refused("not a big-endian ELF32 object")
    shoff, = struct.unpack_from(">I", b, 0x20)
    shentsize, shnum = struct.unpack_from(">HH", b, 0x2E)
    if shentsize != struct.calcsize(SHDR):
        raise Refused("unexpected section header size")
    sh = [list(struct.unpack_from(SHDR, b, shoff + i * shentsize)) for i in range(shnum)]
    # name, type, flags, addr, offset, size, link, info, addralign, entsize
    symtabs = [i for i, s in enumerate(sh) if s[1] == SHT_SYMTAB]
    if len(symtabs) != 1:
        raise Refused("expected one symbol table")
    st = sh[symtabs[0]]
    strtab = sh[st[6]]

    def name_at(off: int) -> str:
        start = strtab[4] + off
        return b[start:b.index(0, start)].decode("latin-1")

    nsym = st[5] // 16
    syms = [list(struct.unpack_from(SYM, b, st[4] + i * 16)) for i in range(nsym)]
    # name, value, size, info, other, shndx

    relas = []  # (section index of the rela section, target section index)
    referenced = set()
    for i, s in enumerate(sh):
        if s[1] != SHT_RELA:
            continue
        if s[6] != symtabs[0]:
            raise Refused("relocation section with another symbol table")
        relas.append((i, s[7]))
        if sh[s[7]][2] & SHF_ALLOC:
            for k in range(s[5] // 12):
                _, info, _ = struct.unpack_from(RELA, b, s[4] + k * 12)
                referenced.add(info >> 8)

    removed = []
    for idx, s in enumerate(sh):
        if s[1] != SHT_PROGBITS or not s[2] & SHF_ALLOC or s[2] & SHF_EXECINSTR:
            continue
        inside = sorted((y[1], y[2], n) for n, y in enumerate(syms)
                        if y[5] == idx and y[3] & 0xF != STT_SECTION)
        end, gone = 0, []
        for value, size, n in inside:
            y = syms[n]
            if (value != end or size == 0 or y[3] >> 4 != STB_WEAK or y[3] & 0xF != STT_OBJECT
                    or n in referenced or name_at(y[0]) in linked):
                break
            end += size
            gone.append(n)
        if not gone:
            continue
        if end % max(s[8], 1):
            continue  # the rest of the section would lose its alignment: left as compiled
        sec = name_at_sh(b, sh, idx)
        if any(value < end for value, size, n in inside if n not in gone):
            raise Refused(f"{sec}: another symbol lies inside the unlinked bytes")
        section_syms = {n for n, y in enumerate(syms) if y[5] == idx and y[3] & 0xF == STT_SECTION}
        for ri, target in relas:
            r = sh[ri]
            for k in range(r[5] // 12):
                pos = r[4] + k * 12
                off, info, addend = struct.unpack_from(RELA, b, pos)
                if target == idx:
                    if off < end:
                        raise Refused(f"{sec}: a relocation lies inside the unlinked bytes")
                    off -= end
                if info >> 8 in section_syms:
                    if addend < end:
                        if sh[target][2] & SHF_ALLOC:
                            raise Refused(f"{sec}: a relocation points into the unlinked bytes")
                    else:
                        addend -= end
                struct.pack_into(RELA, b, pos, off, info, addend)
        for n, y in enumerate(syms):
            if n in gone:
                removed.append((sec, name_at(y[0]), y[2]))
                y[1], y[2], y[5] = 0, 0, 0
            elif y[5] == idx and y[3] & 0xF != STT_SECTION:
                y[1] -= end
            struct.pack_into(SYM, b, st[4] + n * 16, *y)
        b[s[4]:s[4] + s[5]] = b[s[4] + end:s[4] + s[5]] + bytes(end)
        s[5] -= end
        struct.pack_into(SHDR, b, shoff + idx * shentsize, *s)
    return bytes(b), removed


def _parse(b: bytearray):
    shoff, = struct.unpack_from(">I", b, 0x20)
    shentsize, shnum = struct.unpack_from(">HH", b, 0x2E)
    if b[:4] != b"\x7fELF" or b[4] != 1 or b[5] != 2 or shentsize != struct.calcsize(SHDR):
        raise Refused("not a big-endian ELF32 object")
    sh = [list(struct.unpack_from(SHDR, b, shoff + i * shentsize)) for i in range(shnum)]
    symtabs = [i for i, s in enumerate(sh) if s[1] == SHT_SYMTAB]
    if len(symtabs) != 1:
        raise Refused("expected one symbol table")
    st = sh[symtabs[0]]
    strtab = sh[st[6]]

    def name_at(off: int) -> str:
        start = strtab[4] + off
        return b[start:b.index(0, start)].decode("latin-1")

    syms = [list(struct.unpack_from(SYM, b, st[4] + i * 16)) for i in range(st[5] // 16)]
    return shoff, shentsize, sh, symtabs[0], syms, name_at


def defined_functions(data: bytes) -> set:
    """Names of the functions an object defines."""
    _, _, sh, _, syms, name_at = _parse(bytearray(data))
    return {name_at(y[0]) for y in syms if y[3] & 0xF == STT_FUNC and 0 < y[5] < len(sh)}


def without_dropped_literals(data: bytes, linked: set, target: bytes) -> tuple[bytes, list]:
    """The object without the literals whose only users are weak functions the linker drops from it,
    and (section, name, size) of what went."""
    b = bytearray(data)
    shoff, shentsize, sh, symtab, syms, name_at = _parse(b)
    st = sh[symtab]
    kept_functions = defined_functions(target)
    dropped = []  # (section index, start, end) of each dropped weak function
    for y in syms:
        if (y[3] >> 4 == STB_WEAK and y[3] & 0xF == STT_FUNC and 0 < y[5] < len(sh)
                and sh[y[5]][2] & SHF_EXECINSTR):
            name = name_at(y[0])
            if name in linked and name not in kept_functions:
                dropped.append((y[5], y[1], y[1] + y[2]))
    if not dropped:
        return data, []

    relas = []  # (rela section index, target section index)
    users = {}  # symbol index -> [whether each relocation of a loaded section to it lies in a dropped function]
    for i, s in enumerate(sh):
        if s[1] != SHT_RELA:
            continue
        if s[6] != symtab:
            raise Refused("relocation section with another symbol table")
        relas.append((i, s[7]))
        if not sh[s[7]][2] & SHF_ALLOC:
            continue
        for k in range(s[5] // 12):
            off, info, _ = struct.unpack_from(RELA, b, s[4] + k * 12)
            users.setdefault(info >> 8, []).append(
                any(sec == s[7] and start <= off < end for sec, start, end in dropped))

    removed = []
    for idx, s in enumerate(sh):
        if s[1] != SHT_PROGBITS or not s[2] & SHF_ALLOC or s[2] & SHF_EXECINSTR:
            continue
        inside = sorted((y[1], y[2], n) for n, y in enumerate(syms)
                        if y[5] == idx and y[3] & 0xF != STT_SECTION)
        gone = {n for value, size, n in inside
                if size and syms[n][3] >> 4 == STB_LOCAL and syms[n][3] & 0xF == STT_OBJECT
                and name_at(syms[n][0]).startswith("@") and users.get(n) and all(users[n])}
        if not gone:
            continue
        section_syms = {n for n, y in enumerate(syms) if y[5] == idx and y[3] & 0xF == STT_SECTION}
        if any(users.get(n) for n in section_syms):
            continue  # something reaches this section by offset: which object it means is not ours to say
        # Every byte must belong to one symbol or be zero padding between two.
        end, whole = 0, True
        for value, size, n in inside:
            if value < end or any(b[s[4] + end:s[4] + value]):
                whole = False
                break
            end = value + size
        if not whole or end > s[5] or any(b[s[4] + end:s[4] + s[5]]):
            continue
        # A relocation inside a literal that goes: not a plain literal, leave the section alone.
        own_relocations = [(ri, k) for ri, target_section in relas if target_section == idx
                           for k in range(sh[ri][5] // 12)]
        spans = [(value, value + size) for value, size, n in inside if n in gone]
        if any(lo <= struct.unpack_from(RELA, b, sh[ri][4] + k * 12)[0] < hi
               for ri, k in own_relocations for lo, hi in spans):
            continue
        # The kept objects move up by the bytes dropped ahead of them. Measured in the game: 4-byte and
        # shorter objects (4-aligned) close up. A double behind an odd number of dropped floats is not
        # measured, so such a section is left as compiled and the report shows it.
        moved, shift, cursor, out = {}, 0, 0, bytearray()
        for value, size, n in inside:
            if n in gone:
                shift += size + (-size % 4)
                continue
            if shift % 4 or (shift % 8 and size == 8 and value % 8 == 0) or value - shift < cursor:
                moved = None
                break
            out += bytes(value - shift - len(out)) + b[s[4] + value:s[4] + value + size]
            moved[n] = (value, size, value - shift)
            cursor = value - shift + size
        if moved is None:
            continue
        new_size = cursor + s[5] - end  # the compiler pads between objects, not behind the last one
        out += bytes(new_size - len(out))

        def place(offset: int) -> int:
            for value, size, new in moved.values():
                if value <= offset < value + max(size, 1):
                    return new + offset - value
            return min(offset, new_size)

        for ri, k in own_relocations:
            pos = sh[ri][4] + k * 12
            off, info, addend = struct.unpack_from(RELA, b, pos)
            struct.pack_into(RELA, b, pos, place(off), info, addend)
        for ri, target_section in relas:  # debug information reaching the section by offset
            for k in range(sh[ri][5] // 12):
                pos = sh[ri][4] + k * 12
                off, info, addend = struct.unpack_from(RELA, b, pos)
                if info >> 8 in section_syms and addend >= 0:
                    struct.pack_into(RELA, b, pos, off, info, place(addend))
        sec = name_at_sh(b, sh, idx)
        for n, y in enumerate(syms):
            if n in gone:
                removed.append((sec, name_at(y[0]), y[2]))
                y[1], y[2], y[5] = 0, 0, 0
            elif n in moved:
                y[1] = moved[n][2]
            else:
                continue
            struct.pack_into(SYM, b, st[4] + n * 16, *y)
        b[s[4]:s[4] + s[5]] = out + bytes(s[5] - len(out))
        s[5] = new_size
        struct.pack_into(SHDR, b, shoff + idx * shentsize, *s)
    return bytes(b), removed


def defined_objects(data: bytes) -> set:
    """Names of the data objects an object defines."""
    _, _, sh, _, syms, name_at = _parse(bytearray(data))
    return {name_at(y[0]) for y in syms if y[3] & 0xF == STT_OBJECT and 0 < y[5] < len(sh)}


def without_dropped_vtables(data: bytes, linked: set, target: bytes) -> tuple[bytes, list]:
    """The object without the weak vtables the linker drops from it because the game keeps another file's
    copy, and (section, name, size) of what went.

    A vtable goes only if all of these hold:
      - it is a WEAK object named __vt__... in a loaded, initialised data section;
      - the game has a symbol of that name (symbols.txt) and the unit's target object does not define it:
        the copy the game links is another file's. That the linker takes that file's copy and not this one
        is link_units.py's test (kept_weak_vtables);
      - every byte of its section belongs to exactly one symbol or is zero padding, and nothing reaches the
        section through its section symbol, so the objects behind it can move up by its (4-aligned) size.
    Its own relocations (the slots) go with it. A relocation that refers to it from code or data that stays
    is kept and now refers to an undefined symbol of the same name, which is what the target object has.
    """
    b = bytearray(data)
    shoff, shentsize, sh, symtab, syms, name_at = _parse(b)
    st = sh[symtab]
    target_objects = defined_objects(target)
    relas = [(i, s[7]) for i, s in enumerate(sh) if s[1] == SHT_RELA]
    if any(sh[i][6] != symtab for i, _ in relas):
        raise Refused("relocation section with another symbol table")
    removed = []
    for idx, s in enumerate(sh):
        if s[1] != SHT_PROGBITS or not s[2] & SHF_ALLOC or s[2] & SHF_EXECINSTR:
            continue
        inside = sorted((y[1], y[2], n) for n, y in enumerate(syms)
                        if y[5] == idx and y[3] & 0xF != STT_SECTION)
        gone = {n for value, size, n in inside
                if size and syms[n][3] >> 4 == STB_WEAK and syms[n][3] & 0xF == STT_OBJECT
                and name_at(syms[n][0]).startswith("__vt__") and name_at(syms[n][0]) in linked
                and name_at(syms[n][0]) not in target_objects}
        if not gone:
            continue
        section_syms = {n for n, y in enumerate(syms) if y[5] == idx and y[3] & 0xF == STT_SECTION}
        reached_by_offset = False
        for ri, target_section in relas:
            if not sh[target_section][2] & SHF_ALLOC:
                continue
            for k in range(sh[ri][5] // 12):
                _, info, _ = struct.unpack_from(RELA, b, sh[ri][4] + k * 12)
                if info >> 8 in section_syms:
                    reached_by_offset = True
        if reached_by_offset:
            continue
        end, whole = 0, True
        for value, size, n in inside:
            if value < end or any(b[s[4] + end:s[4] + value]):
                whole = False
                break
            end = value + size
        if not whole or end > s[5] or any(b[s[4] + end:s[4] + s[5]]):
            continue
        spans = [(value, value + size) for value, size, n in inside if n in gone]
        moved, shift, cursor, out = {}, 0, 0, bytearray()
        for value, size, n in inside:
            if n in gone:
                shift += size + (-size % 4)
                continue
            if shift % 4 or (shift % 8 and value % 8 == 0 and size >= 8) or value - shift < cursor:
                moved = None
                break
            out += bytes(value - shift - len(out)) + b[s[4] + value:s[4] + value + size]
            moved[n] = (value, size, value - shift)
            cursor = value - shift + size
        if moved is None:
            continue
        new_size = cursor + (s[5] - end if cursor else 0)
        out += bytes(new_size - len(out))

        def place(offset: int) -> int:
            for value, size, new in moved.values():
                if value <= offset < value + max(size, 1):
                    return new + offset - value
            return min(offset, new_size)

        for ri, target_section in relas:
            r = sh[ri]
            entries = [struct.unpack_from(RELA, b, r[4] + k * 12) for k in range(r[5] // 12)]
            if target_section == idx:
                kept_entries = [(place(off), info, addend) for off, info, addend in entries
                                if not any(lo <= off < hi for lo, hi in spans)]
            else:
                kept_entries = [(off, info, place(addend) if info >> 8 in section_syms and addend >= 0 else addend)
                                for off, info, addend in entries]
            for k, e in enumerate(kept_entries):
                struct.pack_into(RELA, b, r[4] + k * 12, *e)
            if len(kept_entries) != len(entries):
                b[r[4] + len(kept_entries) * 12:r[4] + r[5]] = bytes(r[5] - len(kept_entries) * 12)
                r[5] = len(kept_entries) * 12
                struct.pack_into(SHDR, b, shoff + ri * shentsize, *r)
        sec = name_at_sh(b, sh, idx)
        for n, y in enumerate(syms):
            if n in gone:
                removed.append((sec, name_at(y[0]), y[2]))
                y[1], y[2], y[5] = 0, 0, 0  # undefined now: the references to it stay
            elif n in moved:
                y[1] = moved[n][2]
            else:
                continue
            struct.pack_into(SYM, b, st[4] + n * 16, *y)
        b[s[4]:s[4] + s[5]] = out + bytes(s[5] - len(out))
        s[5] = new_size
        struct.pack_into(SHDR, b, shoff + idx * shentsize, *s)
    return bytes(b), removed


def name_at_sh(b: bytearray, sh: list, idx: int) -> str:
    shstrndx, = struct.unpack_from(">H", b, 0x32)
    start = sh[shstrndx][4] + sh[idx][0]
    return b[start:b.index(0, start)].decode("latin-1")


def write_project(project: Path, symbols: Path, out: Path) -> int:
    """Write OUT/objdiff.json: the project with absolute paths, each unit's base object replaced by its
    linker view under OUT/obj where the view differs from the compiled object."""
    root = project.resolve().parent
    out = out.resolve()
    config = json.loads(project.read_text(encoding="utf-8"))
    linked = linked_names(symbols)
    kept, views = set(), 0
    for unit in config.get("units", []):
        for key in ("target_path", "base_path"):
            if unit.get(key):
                unit[key] = str(root / unit[key])
        base = unit.get("base_path")
        if not base or not Path(base).is_file():
            continue
        src = Path(base)
        inside = os.path.relpath(src, root)
        if inside.startswith(".."):
            print(f"linker_view.py: {src}: outside the project, compared as compiled", file=sys.stderr)
            continue
        view_path = out / "obj" / inside
        target = unit.get("target_path")
        try:
            view, removed = linker_view(src.read_bytes(), linked)
            if target and Path(target).is_file():
                view, vtables = without_dropped_vtables(view, linked, Path(target).read_bytes())
                view, literals = without_dropped_literals(view, linked, Path(target).read_bytes())
                removed += vtables + literals
        except (Refused, struct.error, IndexError, ValueError) as e:
            print(f"linker_view.py: {src}: {e}; compared as compiled", file=sys.stderr)
            continue
        if removed:
            view_path.parent.mkdir(parents=True, exist_ok=True)
            view_path.write_bytes(view)
            unit["base_path"] = str(view_path)
            kept.add(view_path)
            views += 1
    for old in (out / "obj").rglob("*.o") if (out / "obj").is_dir() else ():
        if old not in kept:
            old.unlink()
    for key in ("custom_make", "custom_args", "build_base", "build_target", "watch_patterns"):
        config.pop(key, None)
    out.mkdir(parents=True, exist_ok=True)
    (out / "objdiff.json").write_text(json.dumps(config), encoding="utf-8")
    print(f"linker_view.py: {views} of {len(config.get('units', []))} units compared without their unlinked weak data")
    return 0


def main() -> int:
    args = sys.argv[1:]
    if len(args) == 4 and args[0] == "--project":
        return write_project(Path(args[1]), Path(args[2]), Path(args[3]))
    if len(args) not in (3, 4):
        print("usage: linker_view.py IN.o OUT.o SYMBOLS.txt [TARGET.o] | "
              "linker_view.py --project objdiff.json SYMBOLS.txt OUTDIR", file=sys.stderr)
        return 2
    src, out, symbols = (Path(a) for a in args[:3])
    try:
        linked = linked_names(symbols)
        view, _ = linker_view(src.read_bytes(), linked)
        if len(args) == 4:
            view, _ = without_dropped_vtables(view, linked, Path(args[3]).read_bytes())
            view, _ = without_dropped_literals(view, linked, Path(args[3]).read_bytes())
    except (Refused, struct.error, IndexError, ValueError) as e:
        print(f"linker_view.py: {src}: {e}", file=sys.stderr)
        return 1
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_bytes(view)
    return 0


if __name__ == "__main__":
    sys.exit(main())
