#!/usr/bin/env python3
"""Check that every fused multiply-add the game compiles to is written in its source.

    tools/fused_marks.py              # every unit's object in build/GPOE8P/src (exit 1 if any is short)
    tools/fused_marks.py OBJ...       # just these objects

The objects are those of the build objdiff.json describes (build/GPOE8P unless configure.py was given
--build-dir, --version or --target). Exit 2 if there are none, or binutils are missing or fail on an object.

A fused multiply-add (fmadds, fmsubs, fnmadds, fnmsubs and the double forms) rounds once,
where a multiply then an add rounds twice. CodeWarrior fuses `a * c + b` under
`#pragma fp_contract on`; another compiler may fuse it or not. So every one is spelled in
the source, as an intrinsic (`__fmadds(a, c, b)` ...) or as one of fused.h's FUSED_ macros
(which stay the plain expression for CodeWarrior), and every compiler computes the same.

CodeWarrior's line info is coarse (it often tags a fused instruction with a line a few
statements away, and an inlined one with the caller's line), so this counts per function:
the fused instructions in the object against the marks (intrinsic calls and FUSED_ macro
calls) in the source lines from the end of the previous function in that file to the
function's closing brace. A call to a function-like macro of that file counts the marks in
the macro's body, and a call to an inline defined in a directly included "..." header
counts that inline's marks. A function in a later .text section (a weak inline copy) is
found by name (in the unit or any header it reaches), and so is a function of an object built
without line info (the C library's math): there a mark inside a counted loop counts as many
times as CW can unroll the loop. A static initialiser counts the lines no function owns. Asm functions (the original's instructions)
are counted apart. A function with fewer marks than fused instructions is SHORT: spell its
fused operations (see include/fused.h).
"""
from __future__ import annotations

import argparse
import functools
import json
import os
import re
import subprocess
import sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent


def configured_build() -> Path:
    """The build directory of the configured version and target (build/GPOE8P by default): the directory above
    the `src` that holds every unit's object in objdiff.json, which configure.py writes."""
    try:
        units = json.loads((ROOT / "objdiff.json").read_text(encoding="utf-8"))["units"]
        objects = os.path.commonpath([u["base_path"] for u in units if "base_path" in u])
    except (OSError, ValueError, KeyError, TypeError):
        objects = "build/GPOE8P/src"
    return (ROOT / (objects if Path(objects).name == "src" else "build/GPOE8P/src")).parent.resolve()


def configured_binutils() -> Path:
    """The binutils directory configure.py was last run with: --binutils, else <--build-dir>/binutils (its
    arguments are in build.ninja)."""
    head = ""   # configure_args is written near the top, before any rule
    try:
        with open(ROOT / "build.ninja", encoding="utf-8", errors="replace") as ninja:
            for line in ninja:
                head += line
                if line.startswith("rule "):
                    break
    except OSError:
        pass
    m = re.search(r"^configure_args = (.*)$", re.sub(r" \$\n\s*", " ", head), re.M)
    parser = argparse.ArgumentParser(add_help=False)
    parser.add_argument("--build-dir", type=Path, default=Path("build"))
    parser.add_argument("--binutils", type=Path)
    args, _ = parser.parse_known_args(m[1].split() if m else [])
    return ROOT / (args.binutils or args.build_dir / "binutils")


BUILD = configured_build()


def configured_objects() -> list[Path]:
    """Every unit's object in objdiff.json that exists. Objects that renamed or folded units left in the build
    directory are not the game's, so they are skipped; without objdiff.json, every object under BUILD/src."""
    try:
        units = json.loads((ROOT / "objdiff.json").read_text(encoding="utf-8"))["units"]
        objects = {(ROOT / u["base_path"]).resolve() for u in units if "base_path" in u}
    except (OSError, ValueError, KeyError, TypeError):
        return sorted((BUILD / "src").rglob("*.o"))
    return sorted(o for o in objects if o.exists())
BINUTILS = configured_binutils()
EXE = ".exe" if os.name == "nt" else ""
OBJDUMP = BINUTILS / f"powerpc-eabi-objdump{EXE}"
READELF = BINUTILS / f"powerpc-eabi-readelf{EXE}"
WORKERS = min(32, getattr(os, "process_cpu_count", os.cpu_count)() or 1)
SOURCE_ROOTS = [ROOT / "src", ROOT / "include", ROOT / "libs", ROOT / "middleware"]
FUSED = re.compile(r"\bf(n?m(?:add|sub))s?\.?\s")
MARK = re.compile(r"\b__fn?m(?:add|sub)s?\s*\(|\bFUSED_\w+\s*\(")
BY_NAME = "<by name>"
ASM = "<asm>"
UNROLL = 9   # CW unrolls a counted loop up to 8 times and keeps a copy for the remainder


class ToolError(Exception):
    """A binutils tool could not run, or failed on one or more objects (missing, truncated or not an ELF file)."""


def tool_output(command: list) -> str:
    """The stdout of a binutils command; ToolError if it fails or writes to stderr (readelf reports a section it
    could not read there and still exits 0), so a broken object is never taken for an empty one."""
    name = Path(command[0]).name
    try:
        result = subprocess.run([str(c) for c in command], capture_output=True, text=True)
    except (FileNotFoundError, PermissionError) as e:
        raise ToolError(f"{name} could not run: {e}") from None
    # nm notes an object without symbols on stderr: that object is fine
    stderr = "\n".join(line for line in result.stderr.splitlines() if line.strip() and
                       not line.endswith(": no symbols"))
    if result.returncode or stderr:
        stderr = stderr.replace(f"{command[0]}: ", "").replace("readelf: ", "")   # the tool names itself
        message = " ".join(stderr.split()) or "no message"
        raise ToolError(f"{name} failed on {command[-1]} (exit {result.returncode}): {message}")
    return result.stdout


def _or_tool_error(func, obj: Path):
    try:
        return func(obj)
    except ToolError as e:
        return e


def map_objects(func, objects: list[Path]) -> list:
    """[func(obj) for obj in objects], in worker processes; one ToolError naming the objects a tool failed on."""
    with ProcessPoolExecutor(max(1, min(WORKERS, len(objects)))) as pool:
        try:
            results = list(pool.map(functools.partial(_or_tool_error, func), objects))
        except BaseException:   # a crash or Ctrl-C: don't scan the remaining objects first
            pool.shutdown(wait=False, cancel_futures=True)
            raise
    errors = [str(r) for r in results if isinstance(r, ToolError)]
    if len(errors) > 20:
        errors[20:] = [f"... and {len(errors) - 20} more"]
    if errors:
        raise ToolError("\n".join(errors))
    return results


@functools.cache
def find_source(name: str) -> Path | None:
    """The source file objdump names (a path, or a bare file name looked up under src, include and libs)."""
    path = Path(name)
    if path.is_absolute() or (ROOT / path).exists():
        path = path if path.is_absolute() else ROOT / path
        return path if path.exists() else None
    hits = [hit for root in SOURCE_ROOTS for hit in root.rglob(path.name)]
    return hits[0] if len(hits) == 1 else None


@functools.cache
def source_lines(path: Path) -> list[str]:
    return path.read_text(encoding="utf-8", errors="replace").splitlines()


def text_symbols(obj: Path) -> dict[int, dict[str, tuple[int, int]]]:
    """{n: {name: (offset, size)} of the symbols defined in the object's n-th .text section (1-based)}, from
    `readelf -sSW`."""
    out = tool_output([READELF, "-sSW", obj])
    texts = [int(m[1]) for m in re.finditer(r"^\s*\[\s*(\d+)\]\s+\.text\s", out, re.M)]
    by_index: dict[int, dict[str, tuple[int, int]]] = {}
    for m in re.finditer(r"^\s*\d+:\s+([0-9a-f]+)\s+(\d+)\s+\w+\s+\w+\s+\w+\s+(\d+)\s+(\S+)$", out, re.M):
        by_index.setdefault(int(m[3]), {})[m[4]] = (int(m[1], 16), int(m[2]))
    return {n: by_index.get(index, {}) for n, index in enumerate(texts, 1)}


def functions(objdump: str, symbols: dict[int, dict[str, tuple[int, int]]]) -> dict[tuple[str, str | None], list[int]]:
    """{(function, source file): [fused instructions, first line, last line]} from `objdump -dl`."""
    funcs: dict[tuple[str, str | None], list[int]] = {}
    fn, where, texts = None, None, 0
    for line in objdump.splitlines():
        if line.startswith("Disassembly of section .text"):
            texts += 1
            continue
        m = re.match(r"^[0-9a-f]+ <(.+)>:$", line)
        if m:
            # objdump labels an address with any .text section's symbol at that offset; one from another
            # section does not start a function here (the code goes on with the function before it)
            if m[1] in symbols.get(texts, ()) or not any(m[1] in names for names in symbols.values()):
                fn, where = m[1], None
            continue
        m = re.match(r"^(/?\S+?):(\d+)( \(discriminator \d+\))?$", line)
        if m and texts > 1:
            # objdump looks every .text section's addresses up in the first one's line table, so a function in a
            # later .text section (CW's weak inline copies) gets another function's lines: look it up by name.
            where = (BY_NAME, 0)
            funcs.setdefault((fn, BY_NAME), [0, 0, 0])
            continue
        if m:
            where = (m[1], int(m[2]))
            entry = funcs.setdefault((fn, where[0]), [0, where[1], where[1]])
            entry[1], entry[2] = min(entry[1], where[1]), max(entry[2], where[1])
            continue
        m = re.match(r"^\s+([0-9a-f]+):\s", line)
        if m and FUSED.match(line.split(":", 1)[1].strip() + " "):
            # where a later .text section holds several functions, objdump may have given the start of one
            # another section's label: the symbol table says whose instruction this is
            at = int(m[1], 16)
            owner = fn if texts < 2 else next(
                (name for name, (start, size) in symbols.get(texts, {}).items() if start <= at < start + size), fn)
            funcs.setdefault((owner, where[0] if where else None), [0, 0, 0])[0] += 1
    return funcs


@functools.cache
def macros(path: Path) -> tuple[dict[str, int], frozenset[int]]:
    """{name: marks in its body} for the file's function-like #defines, and the (1-based) lines they span."""
    lines = source_lines(path)
    out, spanned, i = {}, set(), 0
    while i < len(lines):
        m = re.match(r"^\s*#\s*define\s+(\w+)\(", lines[i])
        j = i
        while lines[j].rstrip().endswith("\\") and j + 1 < len(lines):
            j += 1
        if m:
            out[m[1]] = len(MARK.findall("\n".join(lines[i:j + 1])))
            spanned.update(range(i + 1, j + 2))
        i = j + 1
    return out, frozenset(spanned)


@functools.cache
def bodies(path: Path) -> dict[str, list[str]]:
    """{name: [body text of each definition]} for the function bodies defined in a source or header file; an asm
    function's body is ASM (its instructions are the original's, written out)."""
    out: dict[str, list[str]] = {}
    text = "\n".join(source_lines(path))
    for d in re.finditer(r"\b(\w+)\s*\([^();{}]*\)\s*(?:const\s*)?\{", text):
        if d[1] in ("if", "while", "for", "switch"):
            continue
        depth, i = 0, d.end() - 1
        while i < len(text):
            depth += {"{": 1, "}": -1}.get(text[i], 0)
            if depth == 0:
                break
            i += 1
        head = text[text.rfind("\n", 0, d.start()) + 1:d.start()]
        out.setdefault(d[1], []).append(ASM if re.search(r"\basm\b", head) else text[d.end():i])
    return out


@functools.cache
def definitions(path: Path) -> dict[str, int]:
    """{name: marks} for the marked function bodies defined in a source or header file."""
    out = {}
    for name, texts in bodies(path).items():
        marks = max(len(MARK.findall(t)) for t in texts)
        if marks:
            out[name] = marks
    return out


@functools.cache
def included_headers(src: Path) -> tuple[Path, ...]:
    """The headers src includes directly ("..." includes)."""
    out = []
    for line in source_lines(src):
        m = re.match(r'^\s*#\s*include\s+"([^"]+)"', line)
        header = m and next((d / m[1] for d in (src.parent, ROOT / "include") if (d / m[1]).exists()), None)
        if header:
            out.append(header)
    return tuple(out)


@functools.cache
def reachable_headers(src: Path) -> tuple[Path, ...]:
    """The headers src includes directly or through another header ("..." includes)."""
    out: list[Path] = []
    todo = [src]
    while todo:
        for header in included_headers(todo.pop()):
            if header not in out:
                out.append(header)
                todo.append(header)
    return tuple(out)


@functools.cache
def header_inlines(src: Path) -> dict[str, int]:
    """{name: marks} for the marked functions defined in the headers src includes directly."""
    out: dict[str, int] = {}
    for header in included_headers(src):
        for name, marks in definitions(header).items():
            out[name] = max(out.get(name, 0), marks)
    return out


def find_unit(obj: Path) -> Path | None:
    """The source file an object under BUILD/src was compiled from: src/X, libs/X, libs/*/src/X or
    middleware/*/src/X."""
    rel = obj.relative_to(BUILD / "src") if obj.is_relative_to(BUILD / "src") else Path(obj.name)
    for suffix in (".cpp", ".c"):
        name = rel.with_suffix(suffix).as_posix()
        for path in (ROOT / "src" / name, ROOT / "libs" / name, *ROOT.glob(f"libs/*/src/{name}"),
                     *ROOT.glob(f"middleware/*/src/{name}")):
            if path.exists():
                return path
    return None


def loop_bodies(text: str) -> list[tuple[int, int]]:
    """(start, end) offsets of the bodies of the counted for loops in a function body (one comparison in the
    condition; the loops CW unrolls): a brace block, or one statement up to its semicolon."""
    spans = []
    for m in re.finditer(r"\bfor\s*\(", text):
        depth, i = 1, m.end()
        while i < len(text) and depth:
            depth += {"(": 1, ")": -1}.get(text[i], 0)
            i += 1
        parts = text[m.end():i - 1].split(";")
        if len(parts) != 3 or re.search(r"&&|\|\|", parts[1]):
            continue
        while i < len(text) and text[i].isspace():
            i += 1
        if i < len(text) and text[i] == "{":
            depth, j = 0, i
            while j < len(text):
                depth += {"{": 1, "}": -1}.get(text[j], 0)
                if depth == 0:
                    break
                j += 1
        else:
            j = text.find(";", i)
        if j > i:
            spans.append((i, j))
    return spans


def named_marks(unit: Path, fn: str) -> int | None:
    """Marks for a function found by name in its unit or a header it reaches: its body's marks plus, for
    each call in it to a marked function of the unit or its directly included headers (inlined), that function's
    marks. A mark inside a counted loop counts UNROLL times, because CW unrolls those (k_rem_pio2.c's 6 marks are 24 fused instructions);
    that makes the count an upper bound, so a missing mark beside a marked loop can go unseen.
    None for an asm function, whose instructions are the original's."""
    texts = [t for path in (unit, *reachable_headers(unit)) for t in bodies(path).get(base_name(fn), [])]
    if ASM in texts:
        return None
    callees = {**header_inlines(unit), **definitions(unit), **macros(unit)[0]}
    calls = [(re.compile(r"\b%s\s*\(" % name), inner) for name, inner in callees.items() if inner]
    best = 0
    for text in texts:
        loops = loop_bodies(text)
        marks = 0
        for pattern, inner in [(MARK, 1), *calls]:
            for m in pattern.finditer(text):
                marks += inner * (UNROLL if any(a <= m.start() < b for a, b in loops) else 1)
        best = max(best, marks)
    return best


def base_name(mangled: str) -> str:
    """The plain name in CW's mangling (name__Class...F...); structors (__ct__, __dt__) are left whole."""
    m = None if mangled.startswith("__") else re.match(r"^(\w+?)__", mangled)
    return m[1] if m else mangled


def count_marks(path: Path, lo: int, hi: int, inlines: dict[str, int]) -> int:
    """Marks in lines lo..hi (1-based); a call to a marked macro or inline counts the marks in its body."""
    defs, spanned = macros(path)
    text = "\n".join(l for n, l in enumerate(source_lines(path)[lo - 1:hi], lo) if n not in spanned)
    marks = len(MARK.findall(text))
    for name, inner in [*defs.items(), *inlines.items()]:
        if inner:
            marks += inner * len(re.findall(r"\b%s\s*\(" % name, text))
    return marks


def body_end(path: Path, start: int, last: int) -> int:
    """The line closing the outermost brace block that opens at or after start and is still open at line last."""
    lines, spanned = source_lines(path), macros(path)[1]
    depth = 0
    for n in range(start, len(lines) + 1):
        if n in spanned:
            continue
        code = re.sub(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|//.*', "", lines[n - 1])
        for ch in code:
            if ch == "{":
                depth += 1
            elif ch == "}":
                depth -= 1
                if depth == 0 and n >= last:
                    return n
            depth = max(depth, 0)
    return last


def check_object(obj: Path) -> tuple[str, list[str]]:
    """(summary line, SHORT lines) for one object."""
    funcs = functions(tool_output([OBJDUMP, "-dl", "--no-show-raw-insn", obj]), text_symbols(obj))
    # A function's span runs from just after the previous function in the same file (line info can start a line
    # or more into the body) to its closing brace (line info can stop before the last statements).
    ends: dict[Path, int] = {}
    own: dict[Path, list[tuple[int, int]]] = {}
    for (fn, name), (fused, lo, hi) in sorted(funcs.items(), key=lambda kv: (kv[0][1] or "", kv[1][1])):
        src = find_source(name) if name and name != BY_NAME else None
        if src is None or not lo:
            continue
        start = ends.get(src, 0) + 1 if ends.get(src, 0) < lo else lo   # an inline copy reuses its own line
        hi = body_end(src, start, hi)
        ends[src] = max(ends.get(src, 0), hi)
        funcs[(fn, name)] = [fused, start, hi]
        if not fn.startswith("__sinit_"):
            own.setdefault(src, []).append((lo, hi))
    rel = obj.relative_to(BUILD) if obj.is_relative_to(BUILD) else obj
    unit = find_unit(obj)
    total = unknown = asm = 0
    short = []
    for (fn, name), (fused, lo, hi) in sorted(funcs.items(), key=lambda kv: (kv[1][1], kv[0][0])):
        if not fused:
            continue
        total += fused
        src = find_source(name) if name and name != BY_NAME else None
        if src is None or not lo:
            # no line info (a weak copy in a later .text section, or a unit built without it): find it by name
            if unit is None:
                unknown += fused
                continue
            src, lo, hi = unit, 0, 0
            marks = named_marks(unit, fn)
            if marks is None:
                asm += fused
                continue
        else:
            inlines = header_inlines(src) if src.suffix != ".h" else {}
            if fn.startswith("__sinit_"):
                # static initialisers sit between functions: count every line no other function spans
                taken = own.get(src, [])
                marks = sum(count_marks(src, n, n, inlines) for n in range(1, len(source_lines(src)) + 1)
                            if not any(a <= n <= b for a, b in taken))
                lo, hi = 1, len(source_lines(src))
            else:
                marks = count_marks(src, lo, hi, inlines)
        if marks < fused:
            short.append(f"SHORT {src.relative_to(ROOT) if src.is_relative_to(ROOT) else src}:{lo}-{hi} {fn}: "
                         f"{fused} fused, {marks} marked")
    summary = (f"{'SHORT' if short else 'OK'} {rel}: {total} fused"
               + (f", {len(short)} function(s) with fewer marks than fused ops" if short else "")
               + (f", {asm} in asm functions" if asm else "")
               + (f", {unknown} not found in source" if unknown else ""))
    return summary, short


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("objects", nargs="*", type=Path,
                        help="objects to check (default: the configured build's, e.g. build/GPOE8P/src/**/*.o)")
    parser.add_argument("-v", "--verbose", action="store_true", help="print every object, not only the short ones")
    args = parser.parse_args()
    for tool in (OBJDUMP, READELF):
        if not tool.exists():
            parser.exit(2, f"missing {tool}: run `python configure.py && ninja` first\n")
    objects = [o.resolve() for o in args.objects] or configured_objects()
    if not objects:
        parser.exit(2, f"no objects under {BUILD / 'src'}: run `ninja` first\n")
    try:
        results = map_objects(check_object, objects)
    except ToolError as e:
        parser.exit(2, f"{e}\n")
    fused = in_asm = unchecked = short = 0
    for summary, lines in results:
        if args.verbose or lines:
            print(summary)
        for line in lines:
            print("  " + line)
        short += len(lines)
        fused += int(re.search(r": (\d+) fused", summary)[1])
        m = re.search(r"(\d+) in asm functions", summary)
        in_asm += int(m[1]) if m else 0
        m = re.search(r"(\d+) not found in source", summary)
        unchecked += int(m[1]) if m else 0
    print(f"{len(objects)} objects, {fused} fused instructions, {in_asm} in asm functions, {unchecked} not found in "
          f"source, {short} function(s) short")
    if short:
        print("Spell each fused multiply-add in the source: an intrinsic (__fmadds ...) where it matches, else keep "
              "#pragma fp_contract on and wrap the expression in a FUSED_ macro (include/fused.h).")
    return 1 if short else 0


if __name__ == "__main__":
    raise SystemExit(main())
