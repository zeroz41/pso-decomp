#!/usr/bin/env python3
"""Source quality: how much of the matching source still reads as decompiler output.

A byte match proves the code compiles to the original; it says nothing about whether
the source reads as the program's own C/C++. This counts what is left to clean in
src/, include/ and middleware/ (placeholder names, hand-mangled and
flat C spellings of members, raw offsets, casts, decompiler temporaries, units and classes
not in their real home, members written in the wrong class) and compares two revisions, so
a change is measured on the tree instead of described.

Check your change before opening a pull request (working tree against where it
branched from master):
    python tools/source_quality.py
Other revisions, or the whole tree:
    python tools/source_quality.py --base master --head my-branch
    python tools/source_quality.py --tree [REV]
CI runs the same script from master on every pull request and posts the result in the
CI comment. It never fails a pull request; it shows what the change adds and removes.

Every check is a rule: a pattern on the text, a file name, or a relation read from the
declarations across files or from config/ (symbols.txt and splits.txt). What each one means and
how to fix it is in CONTRIBUTING.md, "Source quality". Standard library only.
"""
from __future__ import annotations

import argparse
import bisect
import collections
import contextlib
import dataclasses
import itertools
import json
import math
import os
import re
import subprocess
import sys
import threading
from dataclasses import dataclass
from pathlib import Path
from typing import Container, Iterable, Iterator

import misowned   # tools/misowned.py, next to this file
from extract_config import extract_values   # tools/extract_config.py, next to this file

ROOT = Path(__file__).resolve().parent.parent
# The game, and the middleware the project wrote (MIDDLEWARE_FOLDERS in configure.py: keep the two in step). libs/
# (the SDK, the runtime, MetroTRK) was adapted from other decompilations and is not counted.
MIDDLEWARE_FOLDERS = ("musyx", "cri", "ginja", "ask", "keyboard", "mcfs", "ntinf", "avetcp", "eth", "modem", "ntutl")
MIDDLEWARE_ROOTS = tuple(f"middleware/{folder}/{part}" for folder in MIDDLEWARE_FOLDERS for part in ("src", "include"))
SOURCE_ROOTS = ("src", "include", *MIDDLEWARE_ROOTS)
SOURCE_SUFFIXES = {".c", ".cc", ".cp", ".cpp", ".cxx", ".h", ".hh", ".hpp", ".hxx", ".inc", ".inl"}
HEADER_SUFFIXES = {".h", ".hh", ".hpp", ".hxx", ".inc", ".inl"}
CPP_SUFFIXES = {".cc", ".cp", ".cpp", ".cxx"}           # C++ source files
CXX_FILES = CPP_SUFFIXES | {".hh", ".hpp", ".hxx"}      # C++ files: sources and C++-only headers (.h is either)
MAX_FILE = 4 << 20   # larger files are skipped (no source file comes near this)
WORKTREE = "working tree"


# --- the debt catalog ---------------------------------------------------------------------------------------------

@dataclass(frozen=True)
class Pattern:
    key: str
    name: str                    # short name (the CI comment's table)
    example: str                 # what it looks like in source
    regex: re.Pattern
    group: str
    sources_only: bool = False   # counted in .c/.cpp files only
    needle: re.Pattern | None = None   # text every match contains: files without it are skipped (speed only)
    fix: str = ""                      # how to fix a finding, one line (CONTRIBUTING.md has the long form)


def _p(key: str, name: str, example: str, regex: str, group: str, flags: int = 0,
       sources_only: bool = False, needle: str | None = None, fix: str = "") -> Pattern:
    return Pattern(key, name, example, re.compile(regex, flags), group, sources_only,
                   re.compile(needle) if needle else None, fix)


# how-to-fix lines shared by several checks
_FIX_TYPE = ("use the type the evidence proves (data format, loader, definition, SDK signature) and put one comment "
             "at the declaration stating the game fact that pins it")
_FIX_NAME = "name by evidence; a name the code proves wrong is renamed even if it's old"


GROUPS = {"linkage": "Linkage", "layout": "Layout", "types": "Types", "decompiler": "Decompiler output",
          "names": "Names", "vtables": "Vtables", "placement": "Units and classes", "asm": "Assembly"}

_EXTERN_PATTERN = r'\bextern\s+"C"'
_NEVER = r"(?!)"   # judged by a parser or over the whole tree, not by a pattern (see PARSED and TREE_CHECKS)
# Placeholder offsets in names; real words spelled in hex digits are names, not offsets.
_HEX_OFFSET = (r"(?:0x)?(?!(?i:add|bad|bed|cab|dab|dad|ebb|fab|fad|fed|fee|ace|bee|cafe|face|fade|dead|deaf|beef|"
               r"babe|bead|cede|dace|abbe)\b)[0-9A-Fa-f]{1,4}\b")
_BYTE_TYPE = r"(?:u8|s8|char|unsigned\s+char|signed\s+char|uint8_t|int8_t|byte|undefined1?)"
_OPERAND = r"&?\s*[\w.\->]+(?:\s*\[[^\[\]\n]*\])?"   # p, &p->x, &table[i]
_BYTE_CAST = r"\(\s*(?:const\s+)?" + _BYTE_TYPE + r"\s*\*\s*\)\s*(?:\(\s*" + _OPERAND + r"\s*\)|" + _OPERAND + r")\s*"
_PLUS_OFFSET = r"\+\s*(?:0x[0-9A-Fa-f]+|\d+)\b(?!\s*[\[(])"
_THIS_INIT = (r"(?:\(\s*(?:const\s+)?(?:(?:struct|class)\s+)?[A-Za-z_][\w:]*\s*\*\s*\)"
              r"|(?:reinterpret|static)_cast\s*<[^>]*\*\s*>\s*)\(?\s*this\b")   # (T *)this, static_cast<T *>(this)
_SELF_THIS = r"self\s*=\s*this\s*;"   # self = this; (any other name set to a bare this is often a cursor)
# The integer types a pointer is cast to and back from.
_INT_TYPE = r"(?:[su]addr|u32|s32|u?intptr_t|int|long|unsigned(?:\s+(?:int|long))?)"

# The same catalog and totals as zkit's `quality`.
CATALOG: tuple[Pattern, ...] = (
    # linkage
    _p("extern_c", 'extern "C" declarations', 'extern "C" void TEnemy__update(void *);',
       _EXTERN_PATTERN, "linkage", sources_only=True),
    _p("header_extern_c", 'extern "C" on C++ functions in headers', 'extern "C" void widget_update(TWidget *);',
       _NEVER, "linkage"),
    _p("local_decl", "Prototypes and externs in source files", "void heap_free(void *);",
       _NEVER, "linkage", sources_only=True),
    _p("decl_mismatch", "Declarations that disagree with their definition",
       "s32 draw_sprite(s32 id); defined as void draw_sprite(u8 id)", _NEVER, "linkage",
       fix="include the owner's header in place of the local declaration; if the two disagree, " + _FIX_TYPE),
    _p("extern_c_member_def", 'extern "C" blocks around member definitions',
       'extern "C" { void TWidget::update() {', _NEVER, "linkage", sources_only=True,
       fix='drop the extern "C" block around the members (they keep C++ linkage either way); a free function in '
           "the block whose symbol is C gets extern \"C\" from its header's prototype"),
    _p("self_param", "self receivers in C++", "void widget_draw(TWidget *self)", _NEVER, "linkage"),
    # a definition under extern "C" whose symbol is mangled, or any extern "C" declaration after a declaration the
    # unit gives C++ linkage: CodeWarrior keeps the first linkage, so the build matches while the source says C
    _p("extern_c_cxx", 'C++ functions defined under extern "C"', 'extern "C" { void widget_reset(TWidget *w) {',
       _NEVER, "linkage", sources_only=True,
       fix='drop the extern "C" around the function (its other declarations and the header\'s prototype give it '
           "C++ linkage); if its symbol is C, give the header's prototype extern \"C\" instead"),
    # a library header the game's code includes that brings in the SDK's types.h and with it the SDK's libc headers
    _p("sdk_types", "Game includes that reach the SDK's types.h", "#include <dolphin.h>",
       _NEVER, "linkage",
       fix="in the library header named, write #include <types.h> for <dolphin/types.h> (as dolphin/card.h does: the "
           "game's flags find include/types.h, the SDK's its own; \"types.h\" would make g++ read the SDK's copy next "
           "to the header); check the includers' objects with check_pr"),
    _p("static_init", "Hand-written static initializers",
       '__declspec(section ".ctors") static void *const init = (void *)__sinit_TWidget_cpp;', _NEVER, "linkage",
       sources_only=True, needle=r"ctors"),
    _p("mangled_member", "Hand-mangled member names", "update__6TEnemyFv",
       r"\b[A-Za-z_]\w*?__\d+[A-Za-z_]\w*?F\w*\b", "linkage"),
    _p("mangled_free", "Hand-mangled free functions", "helper__Fv", r"\b[A-Za-z_]\w*?__F[A-Za-z]\w*\b", "linkage"),
    _p("mangled_itanium", "Itanium-mangled names", "_ZN6TEnemy6updateEv",
       r"\b_Z(?:N|L|T[VIS])?\d*[A-Za-z_]\w*\b", "linkage"),
    # Class__method: a member spelled as a C function, so its symbol is a flat C name instead of the
    # mangled method__<len>ClassF... and its receiver is a void * instead of `this`.
    _p("flat_name", "Members spelled as C names", "TEnemy__update",
       r"\b(?![A-Za-z0-9_]*__(?:\d|F[A-Za-z]|(?:sub|data)_[0-9A-Fa-f]{6}|vt\d))"
       r"(?=[A-Z](?:[A-Z0-9]|_(?!_))*(?:[a-z]|\d__))[A-Z][A-Za-z0-9]*(?:_[A-Za-z0-9]+)*__[a-z_][A-Za-z0-9_]*\b", "linkage"),
    # layout
    _p("raw_offset", "Byte-pointer offsets", "(u8 *)p + 0x30",
       r"\(\s*" + _BYTE_CAST + r"\)\s*" + _PLUS_OFFSET + "|" + _BYTE_CAST + _PLUS_OFFSET, "layout"),
    _p("offset_cast", "Casts of pointer plus offset", "(Vec *)(p + 0x178)",
       r"(?<!\*)(?<!\*\s)(?<!\*\()(?<!\*\s\()(?<!\*\(\s)"
       r"\(\s*(?:const\s+)?[A-Za-z_]\w*\s*\*+\s*\)\s*\(\s*[\w.\->]+\s*\+\s*0x[0-9A-Fa-f]+\s*\)",
       "layout"),
    _p("punned_deref", "Type-punned dereferences", "*(f32 *)&x, *(s32 *)(p + 0x18)",
       r"\*\s*(?:\(\s*)?\(\s*(?:(?:const|volatile)\s+)*[A-Za-z_][\w:]*(?:\s+[A-Za-z_]\w*)*\s*\*+\s*(?:const\s*)?\)\s*"
       r"(?:\(\s*)?(?:&|\(\s*[^()]*?\+\s*(?:0x[0-9A-Fa-f]+|\d+)\s*\))", "layout"),
    _p("offset_member", "Offset-named fields", "unk_30, m_c, field_96, unresolved_20, set_field_378, ->x7A, ->b9",
       r"\b(?:m_|unk_?|unknown_?|unresolved_|field_?|mbr_)" + _HEX_OFFSET +
       r"|\b[A-Za-z]\w*?_(?:field|unk|unknown)_?" + _HEX_OFFSET +
       r"|(?:->|\.)\s*(?!f(?:32|64)\b)f(?=[0-9A-Fa-f]*\d)[0-9A-Fa-f]{2,4}\b|\b[a-z]\w*Field_?(?=[0-9A-Fa-f]*\d)[0-9A-Fa-f]{1,4}\b"
       r"|(?:->|\.)\s*(?!f[0-9A-Fa-f]{2,4}\b)(?![usf](?:8|16|32|64)\b)(?!m[0-3][0-3]\b)(?!ip\d+\b)(?!sp[0-9A-F])"
       r"[a-z]{1,2}(?=[0-9A-F])(?=[0-9A-Fa-f]*\d)[0-9A-Fa-f]{2,4}\b"
       r"|(?:->|\.)\s*[bfhw][0-9A-F]\b", "layout"),   # one hex digit: byte, field, half or word at 0-F
    _p("pad_access", "Padding fields read or written", "p->pad_3E = 0", _NEVER, "layout"),
    _p("offsetof_access", "offsetof as an address", "bytes[offsetof(TWidget, pos)], p + offsetof(TWidget, pos)",
       r"(?:[\w)\]]\s*\+\s*\(?\s*|\[\s*)offsetof\s*\([^()\n]*\)", "layout", needle=r"offsetof"),
    _p("value_offset", "Byte offsets from a call or expression", "(s8 *)get_entry(1) + 0x20, (u8 *)(a->b()) + n",
       _NEVER, "layout",
       fix="give the function or field the type it holds, get_entry() returning TWidgetItem *, and read the member"),
    _p("scalar_deref", "Objects read through a scalar pointer", "*(u16 *)entry with TWidgetItem *entry", _NEVER, "layout",
       fix="read the member at the start of the object, entry->flags: with a vtable the first bytes are the vtable "
           "pointer on other compilers"),
    _p("scalar_view", "Objects indexed as scalars", "((s16 *)this)[9], ((u32 *)widget)[i]", _NEVER, "layout"),
    _p("byte_view", "Values read a byte at a time", "((u8 *)&value)[3]", _NEVER, "layout",
       fix="read the field the bytes belong to, or shift and mask the value; " + _FIX_TYPE),
    _p("byte_arg", "Objects passed to functions as bytes", "copy_join_lobby_entry((u8 *)&e, (u8 *)entries)",
       _NEVER, "layout",
       fix="give the parameter the object's type, `const TPlyJoinLobbyEntry *`, and pass `&e` (a call through a "
           "function pointer: the typedef's parameter); a copy of a whole object is an assignment or the class's "
           "copy constructor"),
    _p("byte_param_view", "Byte parameters the body reads as a record", "TItem(u8 *item) { ((TItemData *)item)->",
       _NEVER, "layout", fix="declare the parameter as the record, `TItemData *item`, and pass the record; a raw "
                             "file or packet becomes records where it is read, with one cast there"),
    _p("cast_chain", "Pointer casts of byte or void casts", "(TWidget *)(u8 *)&w, (T *)((void *)p)", _NEVER,
       "layout", fix="one cast to the type wanted, `(TWidget *)p`, or none: the inner cast changes nothing the "
                     "outer one does not"),
    _p("byte_count", "Byte counts written as numbers", "memcpy(dst, src, 0x30), sys_alloc(0x1C)", _NEVER, "layout",
       fix="sizeof the object, type or field the bytes belong to (or count * sizeof one element); a count of 4 "
           "that clears or copies one pointer-sized slot is that slot's size, `memset(messages[i], 0, "
           "sizeof(*messages[i]))`"),
    _p("size_assert", "Hand-written size asserts", "typedef char check[sizeof(T) == 8 ? 1 : -1];", _NEVER,
       "layout"),
    _p("blob_type", "Size-named blob types", "ByteBlock_28", r"\bByteBlock_?(?:0x)?[0-9A-Fa-f]{1,4}\b", "layout",
       needle=r"ByteBlock"),
    _p("overlay_type", "Structs only reached by casts", "struct PhaseView { u8 pad[0x28]; s32 phase; };", _NEVER,
       "layout"),
    _p("endian_union", "Word/byte-struct unions without PSO_LITTLE_ENDIAN",
       "union Color { u32 value; struct { u8 a, r, g, b; } channels; };", _NEVER, "layout", needle=r"union",
       fix="order the four byte fields by #if PSO_LITTLE_ENDIAN from ByteOrder.h so each named byte is the same "
           "lane of the 32-bit word on both big-endian and little-endian CPUs"),
    _p("duplicate_type", "Record types copied under another name", "(RadarDot *)&radar_marker_buffer (RadarMarker's "
       "fields)", _NEVER, "layout",
       fix="keep the type the owner header declares, convert every use of the copy and drop the cast; run "
           "tools/sym_sync.py --write if a mangled name changes"),
    # types
    _p("fp_cast", "Function-pointer casts", "((void (*)(T *))p)(x)",
       r"\(\s*[A-Za-z_][\w:\s\*&<>,]*\(\s*\*+\s*\)\s*\([^()]*\)\s*\)\s*(?!\(\s*" + _INT_TYPE + r"\s*\))[\w(*&]",
       "types"),
    _p("string_cast", "Strings cast to integers or void *", '(saddr)"file.gvm"',
       r"\(\s*(?:" + _INT_TYPE + r"|(?:const\s+)?void\s*\*)\s*\)\s*\"", "types"),
    _p("ghidra_type", "Ghidra types", "undefined4", r"\bundefined[1248]?\b", "types"),
    _p("address_type", "Address-named types", "TUnk_804806E8",
       r"\b(?:struct|class|union)\s+[A-Za-z]\w*?_[0-9A-Fa-f]{8}\w*"
       r"|\b(?!(?:lbl|fn|FUN|func|sub|DAT|PTR|dat|jumptable|switch)_)[A-Za-z]\w*?_[0-9A-Fa-f]{8}\w*(?=\s*(?:[*&]|::|<))",
       "types"),
    _p("hash_type", "Hash-named types", "VObj_18_4a35f9", r"\b[A-Z][A-Za-z]*_(?:[0-9A-Fa-f]{1,3}_)?(?=[0-9a-f]*\d)[0-9a-f]{6}\b",
       "types"),
    _p("retype_macro", "Re-typing macros", "#define g (*(T *)&g)",
       r"#\s*define\s+(\w+)\s+\(\s*\*\s*\([^)]*\*\s*\)\s*&\s*\1\s*\)"
       r"|#\s*define\s+(\w+)\s+\(\s*\([^)]*\(\s*\*\s*\)\s*\([^)]*\)\s*\)\s*\2\s*\)", "types"),
    # a lower-case object-like macro standing in for an expression (re-typing macros are counted above)
    _p("alias_macro", "Object macros for values", "#define obj ((T *)this), #define SELF ((T *)this)",
       r"(?m)^[ \t]*#[ \t]*define[ \t]+(?!_|nullptr\b)([a-z]\w*)[ \t]+"
       r"(?!\(\s*\*\s*\([^)]*\*\s*\)\s*&\s*\1\s*\)|\(\s*\([^)]*\(\s*\*\s*\)\s*\([^)]*\)\s*\)\s*\1\s*\))\S[^\n]*"
       r"|^[ \t]*#[ \t]*define[ \t]+(?!NULL\b)[A-Z_][A-Z0-9_]*[ \t]+\(?\s*\(\s*(?:const\s+)?(?:(?:struct|class)\s+)?"
       r"[A-Za-z_]\w*\s*\*+\s*\)\s*\(?\s*[A-Za-z_&][^\n]*",
       "types", needle=r"define[ \t]+\w"),
    _p("this_alias", "Aliases of this", "TWidget *self = (TWidget *)this;",
       r"\b[A-Za-z_][\w:]*\s*\*\s*(?:const\s+)?(?:\w+\s*=\s*" + _THIS_INIT + r"\s*\)?\s*;|" + _SELF_THIS + ")",
       "types", needle=r"this"),
    # an integer cast to a pointer (a round trip when the integer was a pointer), and a pointer cast to an integer
    _p("ptr_int_roundtrip", "Casts between pointers and integers", "(T *)(u32)p, (u32)(T *)p",
       r"\(\s*(?:const\s+)?[A-Za-z_]\w*\s*\*+\s*\)\s*\(\s*" + _INT_TYPE + r"\s*\)"
       r"|\(\s*" + _INT_TYPE + r"\s*\)\s*\(\s*(?:const\s+)?[A-Za-z_]\w*\s*\*+\s*\)"
       # pointer arithmetic done on an integer: (T *)((u32)p + 0x10)
       r"|\(\s*(?:const\s+)?[A-Za-z_]\w*\s*\*+\s*\)\s*\(\s*(?:\(\s*)?\(\s*" + _INT_TYPE
       + r"\s*\)\s*[\w.\->]+(?:\s*\([^()]*\))?\s*\)?\s*[-+]", "types"),
    _p("repeat_cast", "Values cast to one type again and again", "((TWidget *)p)->x = ((TWidget *)p)->y;", _NEVER,
       "types"),
    _p("paren_cast_ident", "Casts of parenthesized names", "(s32)(count), (u8 *)(p->buf), (u32)(0xFF000000)",
       _NEVER, "types", fix="drop the parentheses, `(s32)count`, and the cast too where the value has that type"),
    _p("zero_u", "Unsigned zeros as whole values", "if (flags != 0U), x = 0U;, return 0U;", _NEVER, "types",
       fix="plain `0`; a `0U` that makes a signed compare unsigned (`cmplwi`) means the compared value is "
           "unsigned: declare it so"),
    # casts judged by the declared type of what they cast (typed_casts()): a local, parameter or file-scope variable
    _p("redundant_cast", "Casts to the type a value already has", "TWidget w; f((TWidget *)&w);", _NEVER, "types",
       fix="drop the cast: the value has that type already (u16 id; return id;)"),
    _p("void_value", "void * values cast back to a type", "void *w = ...; ((TWidget *)w)->x", _NEVER, "types",
       fix="type the parameter or field the value comes from, `TWidget *w`, and convert its callers; a byte view "
           "of a `void *` parameter, `((u8 *)w)[i]`, only trades byte_count for void_value"),
    _p("pointer_as_int", "Pointers and addresses cast to integers", "f((saddr)&pos), (u32)widget", _NEVER,
       "types"),
    _p("address_int", "Address-sized integers", "uaddr handler; (saddr)value", _NEVER, "types",
       fix="a pointer to what the address holds; " + _FIX_TYPE),
    _p("fn_cast", "Functions cast to another function type", "(PsoCommandFn)handle_6x48", _NEVER, "types",
       fix="give the function, or the table or parameter holding it, the signature it is called with; "
           + _FIX_TYPE),
    _p("call_cast", "Calls cast to the type they return", "(const char *)get_guild_text(index)", _NEVER, "types",
       fix="drop the cast: the function returns that type; where the cast drops a const, `(char *)f()`, the value "
           "is read only: declare what holds it `const char *`"),
    _p("cross_cast", "Pointers cast to an unrelated class", "TPlayer *p; ((TWidget *)p)->f()", _NEVER, "types"),
    _p("void_arg", "void * casts on arguments", "f((void *)widget)", _NEVER, "types", needle=r"void",
       fix="pass the pointer itself, it converts to void * by itself; for const data, a const parameter where the "
           "function only reads it, else const_cast to the data's own pointer type"),
    _p("void_function", "Functions kept as void *", "params->on_hit = (void *)spawn_hit_effect;", _NEVER,
       "types"),
    _p("void_table", "Tables of void pointers", "void *handlers[] = {",
       r"\bvoid\s*\*\s*(?:const\s+)?(?!(?i:\w*(?:vt|vtable|vtbl)))\w+\s*\[[^\]\n]*\]\s*(?:\[[^\]\n]*\]\s*)*=\s*\{"
       r"(?!(?:\s|,|0\b|NULL\b)*\})",   # all zero is no initializer: buffers to fill, not a table
       "types", needle=r"void"),
    _p("byte_new", "Allocations by byte count", "operator new(0x1C)",
       r"\boperator\s+new\s*\(\s*(?:0x[0-9A-Fa-f]+|\d+)[uUlL]*\s*\)", "types", needle=r"operator"),
    _p("cast_macro", "Function macros that cast their arguments", "#define HP(p) (((TObjAction *)(p))->hp)", _NEVER,
       "types", needle=r"define"),
    _p("static_this", "Own members called with this", "TWidget::update(this, dt)", _NEVER, "types",
       needle=r"this"),
    _p("self_qual_call", "Own members called through the class name", "TWindowDD::append_char(buf, &pos)",
       _NEVER, "decompiler",
       fix="drop `C::`: a member calls its own class's members unqualified; keep it only to call a virtual "
           "non-virtually"),
    _p("base_qual_call", "Inherited members called through the base class name", "TObjEneDD::check_v2_mode(...)",
       _NEVER, "decompiler",
       fix="drop `Base::`: a member calls what its class inherits unqualified; keep it only to call a virtual "
           "non-virtually or to reach a member the class or a class between hides"),
    _p("self_qual_data", "Own statics, enumerators and types named through the class name",
       "m_name = TObjBoss7Dust::name;", _NEVER, "decompiler", needle=r"::",
       fix="drop `C::`: inside a member of C, `name` already finds C's static members, enumerators and nested "
           "types; keep it only where a local of the same name hides the member"),
    _p("base_this_cast", "Casts of this to its own base class", "((TItemWeapon *)this)->get_tp()", _NEVER,
       "types", fix="the member as it is, `get_tp()`, or `TItemWeapon::get_tp()` where the class hides a "
                    "non-virtual one; a cast of this to a class it derives from changes nothing"),
    _p("int_double_cast", "Widening casts under another cast", "(f32)(s32)adv for u8 adv", _NEVER, "types",
       fix="convert the value as it is declared, `(f32)adv`; on assignment to an int drop the outer cast "
           "(`(s32)(u16)x` -> `(u16)x`); a signed step before a float or a signed compare is real on CW, so write "
           "the wrap as `x & 0xFFFF`, or fix the declaration (a parameter declared s32 that is an s16)"),
    _p("rvalue_addr", "Addresses of temporaries outside #ifdef __MWERKS__",
       "VecCopy(&dst, &static_cast<const Vec &>(get_pos()))", _NEVER, "types", needle=r"&",
       fix="assign the returned value to a named local and take its address; where MWCC's bytes require the "
           "temporary, guard it with #ifdef __MWERKS__ and use a named local in the #else arm"),
    # decompiler output
    _p("dummy_local", "Local arrays nothing uses", "u8 pad[0x10];", _NEVER, "decompiler",
       fix="find the real local the space belongs to (a struct passed by address, a buffer of the right type) or "
           "the size of a type that is wrong; then drop the array"),
    _p("fake_array", "Local arrays only used at element 0", "s16 buf[8]; buf[0] = 1; f(&buf[0]);", _NEVER,
       "decompiler",
       fix="a scalar of the element type, `s16 type;` and `&type`; where `&buf[0]` is cast to another type, a "
           "local of that type; the rest of the array's space belongs to another local or to an inline's locals"),
    _p("open_coded_inline", "Inline bodies written out again", "tmp.len = e->len; ret = udp_send(e->socket, &tmp);"
       " beside an inline with that body", _NEVER, "decompiler",
       fix="call the inline, `ret = dns_send_query(e, found);`, and drop the locals the written-out copy declared for "
           "it (they are often dummy_local or fake_array hits); a function whose whole body is the inline's calls it"),
    _p("volatile_pun", "Plain objects read or written as volatile", "*(const volatile f32 *)&divisor, "
       "((volatile u16 *)ids)[i]", _NEVER, "decompiler",
       fix="read or write the object as it is declared, `panarms_beam_up_speed`; a volatile that keeps a load or a "
           "store in place stands for the original's statement order or a local it kept; a hardware register is "
           "volatile in its own declaration (`vu16 *`) and an integer address cast is not counted"),
    _p("repeat_define", "Macros defined twice in one file", "#define TOBJECT_CPP ... #define TOBJECT_CPP", _NEVER,
       "decompiler",
       fix="drop the second #define: the first already holds wherever the second is reached; a header that needs "
           "the macro gets it from the first, so keep that one before the first include that tests it"),
    _p("goto", "goto in game code", "goto busy;", _NEVER, "decompiler",
       fix="write the flow the branches make: if/else, a loop with break or continue, an early return; CW lays out "
           "a while as `b test; body; test: ...; bne body`"),
    _p("once_loop", "Loops that never repeat", "while (busy()) { code = -1; return -1; }", _NEVER, "decompiler",
       fix="an if: a loop whose body always leaves is a form picked for CW's block order; find the flow the "
           "original had (the test is often inlined or shared with a real loop)"),
    _p("this_null", "this tested against NULL", "if (this == NULL || !is_active())", _NEVER, "decompiler",
       fix="this is never null: the test is a caller's null-checked call written out in the member; give the "
           "class a static inline that takes the pointer, `if (TObjPlayer::is_active(player))`, or test the "
           "pointer where the caller has it"),
    _p("comma_expr", "Comma expressions", "obj = (0, &request); f((0, x))", _NEVER, "decompiler",
       fix="the value alone, `obj = &request;`; a statement the comma sequenced goes on its own line before it; "
           "a condition `(x = y, x OP k)` is `(x = y) OP k` (if the operands come out swapped, nest the ifs); a "
           "comma that only delays an operation is often an in-place compound, `t *= t`"),
    _p("self_cast_assign", "Casts of a variable combined with itself", "this->flags = (s32)(this->flags | 0xC00);",
       _NEVER, "decompiler", fix="the compound assignment, `this->flags |= 0xC00;`: a 32-bit cast of a 32-bit "
                                 "result changes nothing"),
    _p("zero_multiply", "Multiplications by zero", "u8 *lo = &p[(page == other) * 0];", _NEVER, "decompiler",
       fix="the value it is, `p` or `0`; if bytes change, the other operand is code the original runs: write the "
           "call or statement it belongs to (often an inline whose result goes unused)"),
    _p("cntlzw_bool", "Leading-zero counts as tests", "(u32)__cntlzw(flags & 4) >> 5", _NEVER, "decompiler",
       fix="the test it computes, `(flags & 4) == 0`, `!(a < b)`; CW emits the same cntlzw/srwi for it (if a "
           "returned bool comes out as rlwinm, the value was an int: `x == 0 ? 1 : 0`, `a == b ? 1 : 0` with the "
           "operands in the subtraction's order; float and flag tests take the if-form)"),
    _p("pragma_balance", "Unbalanced pragma push and pop", "#pragma push with no #pragma pop", _NEVER, "decompiler",
       fix="close each `#pragma push` with a `#pragma pop` in the same file, around the code that needs it"),
    _p("complement_mask", "Masks spelled as the bits they keep", "flags &= 0xFFFFFEFF;", _NEVER, "decompiler",
       fix="the complement of what is cleared, `flags &= ~0x100;`, by its name where the bit has one "
           "(`&= ~STATE_ACTIVE`); `(size + 0x1F) & ~0x1F` for an alignment"),
    _p("yoda_float_cmp", "Float literals on the left of an equality", "0.0f == get_health()", _NEVER, "decompiler",
       fix="the value first, `get_health() == 0.0f`; CW compares the same either way for == and !=, while an "
           "ordered compare keeps the order written (fcmpo), so `0.0f < x` is left as it is"),
    _p("stale_kept", "Kept-form lines holding no finding", 'KEPT_FORMS "ternary_bool" naming a line with no ?:',
       _NEVER, "decompiler",
       fix="point the entry at the kept form's line (edits above it shift it: re-key KEPT_FORMS when you edit a "
           "file it lists), or drop the entry when the form is gone"),
    _p("ternary_bool", "Truth values chosen with ?:", "return x == 4 ? 1 : 0;", _NEVER, "decompiler",
       fix="the test itself, `return x == 4;`, `!c` for `c ? 0 : 1`; where bytes change (CW branches over a ?: "
           "and sets a plain test) the ?: is the original's: list the line in KEPT_FORMS with the reason"),
    _p("flag_var_bool", "Truth values built in a local", "r = 0; if (c) { r = 1; } return r;", _NEVER,
       "decompiler", fix="return the test, `return c;` (`!c` for 1 then 0); in a function that returns an int CW "
                         "turns a returned test into a bool (`clrlwi`), so there the local can be the original's"),
    _p("empty_then", "Empty then branches", "if (c) { } else { f(); }", _NEVER, "decompiler",
       fix="the opposite test, `if (!c) { f(); }`, or the inverted compare on integers (`a > b` for `a <= b`)"),
    _p("bare_block_body", "Function bodies inside a bare block", "void f() { { g(); } }", _NEVER, "decompiler",
       fix="drop the inner braces; a local the block declared goes to the top of the body"),
    _p("dest_cast_assign", "Casts to the type being assigned", "s16 n; n = (s16)(a + b);", _NEVER, "decompiler",
       sources_only=True, fix="the value alone, `n = a + b;`: the assignment converts to n's type; a float or "
                              "pointer operand keeps its explicit conversion"),
    _p("shift_mask_test", "Single-bit tests spelled as a shift", "return (flags >> 8) & 1;", _NEVER, "decompiler",
       fix="the bit's mask, `return (flags & 0x100) != 0;`, `if (flags & 0x100)`, by its name where the bit has one"),
    _p("two_step_build", "Values built in two statements", "x = base; x += offset;", _NEVER, "decompiler",
       fix="one assignment, `x = base + offset;`; where bytes change (CW keeps a pointer's two adds, or the "
           "first value in its own register) the two statements are the original's: list them in KEPT_FORMS"),
    _p("decomp_temp", "m2c temporaries", "temp_r3, var_f31", r"\b(?:temp|var)_[rfa]\d+(?:_\d+)?\b", "decompiler"),
    _p("stack_local", "Stack-slot locals", "sp1C", r"\bsp[0-9A-F]{1,3}\b", "decompiler"),
    _p("arg_name", "Numbered parameters", "arg0, farg1, arg2_, param1",
       r"\bf?arg_?\d+(?:_\w*)?\b|\bparam\d+\b", "decompiler"),
    _p("ghidra_temp", "Ghidra temporaries", "iVar1, param_1",
       r"\b(?:[a-z]{1,3}Var\d+|param_\d+|local_[0-9a-fA-F]+|unaff_\w+|extraout_\w+|auStack_\w+|"
       r"in_(?:[a-z]{1,4}\d+|lr|ctr|xer|fpscr|fpcr|sp|pc|nzcv|tpidr\w*|stack_[0-9a-fA-F]+|[A-Z]\w*))\b",
       "decompiler"),
    _p("m2c_macro", "m2c macros", "M2C_FIELD", r"\bM2C_\w+", "decompiler"),
    _p("address_comment", "Address comments", "// moved from 0x8043E828, // was fn_80123456", _NEVER,
       "decompiler"),
    _p("register_name", "Register-style names", "f32 f31; void f(s32 r3)", _NEVER, "decompiler"),
    _p("decomp_label", "Decompiler labels", "goto block_12;",
       r"(?m)\bgoto\s+(?:block|loop|label|lbl|L|bb|jump|case|lab)_?[0-9A-Fa-f]+\b"
       r"|^\s*(?:block|loop|label|lbl|bb|lab)_?[0-9A-Fa-f]+\s*:(?!:)", "decompiler",
       needle=r"goto|(?:block|loop|label|lbl|bb|lab)_?[0-9A-Fa-f]+\s*:"),
    _p("permuter_var", "Permuter variables", "new_var2, phi_r3", r"\bnew_var\d*\b|\bsaved_reg_\w+|\bphi_[rf]\d+\b",
       "decompiler", needle=r"new_var|saved_reg_|phi_"),
    _p("no_op", "No-op statements", "x = x; if (1), extern \"C\" {}", _NEVER, "decompiler",
       fix="delete it; `x = x` on a volatile is a real read and write and is not flagged, so a hit is plain dead "
           "code (if the bytes change, a register or a load order depended on it: find the real statement)"),
    # names
    _p("data_label", "Address-named data", "lbl_8045A010",
       r"\b(?:lbl|DAT|PTR|dat)_[0-9A-Fa-f]{6,16}\b|\b\w+__data_[0-9A-Fa-f]{6,16}\b", "names"),
    _p("function_placeholder", "Address-named functions", "fn_80123456, TEnemy__sub_80123456",
       r"\b(?:fn|FUN|func|sub)_[0-9A-Fa-f]{6,16}\b|\b\w+__sub_[0-9A-Fa-f]{6,16}\b", "names"),
    _p("address_in_name", "Names built on an address", "call_36A90_with_1",
       r"\b(?!(?:lbl|fn|sub|func|dat|ptr|jumptable|switch|temp|var|arg|sp|text|data|bss|rodata)_[0-9A-F])"
       r"[a-z][a-z0-9]*(?:_[a-z][a-z0-9]*)*_(?=[0-9A-F]*\d)[0-9A-F]{5,8}_[A-Za-z0-9]\w*\b", "names"),
    _p("hex_name", "Names holding hex numbers", "set_mode_0x15", r"\b[A-Za-z_]\w*?0x[0-9A-Fa-f]+\w*", "names",
       needle=r"0x"),
    _p("address_ident", "Other address-named identifiers", "Thing_80123456", _NEVER, "names"),
    _p("param_name_split", "Placeholder parameters named on the other side",
       "f(int arg0); / f(int count) {", _NEVER, "names"),
    _p("number_name", "Names built on a constant", "set_flag_400, run_step_4430", _NEVER, "names",
       fix="name what the constant means; " + _FIX_NAME),
    _p("vague_name", "Names that say nothing", "controller_stuff, m_smth, G_Unknown_6x57", _NEVER, "names",
       fix=_FIX_NAME),
    # vtables
    _p("vtable_symbol", "Vtable symbols in source", "__vt__6TEnemy", r"\b__vt__\d+\w+|\b_ZTV\w+|\b\w+__vtable\b",
       "vtables"),
    _p("hand_vtable", "Hand-written vtables", "void *TEnemy_vtable[] = {",
       r"\bvoid\s*\*\s*(?:const\s+)?\w*(?:vt|vtable|vtbl)\w*\s*\[\s*\d*\s*\]\s*=", "vtables", flags=re.I),
    _p("filler_virtual", "Filler virtuals", "virtual void reserved_3();",
       r"CAT\s*\(\s*\w+\s*,\s*__LINE__\s*\)|\bvirtual\s+\w[\w\s\*&]*\b(?:reserved|virtual|slot|dummy|pad)_?\d+\s*\(",
       "vtables"),
    _p("slot_name", "Slot-numbered names", "vfunc_67, TEnemy__vt82, ->m4()",
       r"\bvfunc_?\d+(?!\d)|\bvf(?!(?:32|64)\b)\d+\b|\b[A-Za-z_]\w*?__vt\d+(?!\d)"
       r"|(?:->|\.)\s*(?:(?![bfhw]\d\b)[a-z]{1,2}\d|m[0-3][0-3])\s*\(", "vtables"),
    _p("local_virtual", "Virtuals in source files", "virtual void draw();",
       r"(?m)^\s*virtual\b[^;{]*[;{]", "vtables", sources_only=True),
    # where units and classes live
    _p("address_unit", "Units named after an address", "TEnemy_80123456.cpp", _NEVER, "placement"),
    _p("local_class", "Classes declared in source files", "struct EnemyView : TObject {", _NEVER, "placement",
       sources_only=True),
    _p("duplicate_class", "Classes declared in more than one file", "class TEnemy {", _NEVER,
       "placement"),
    _p("duplicate_decl", "Functions declared in more than one header", "void heap_free(void *); (two headers)",
       _NEVER, "placement"),
    _p("undefined_member", "Members declared but never defined", "static void set_mode(void *, int); (no body)",
       _NEVER, "placement", fix="drop the declaration: no source defines it and the game has no symbol for it; "
                                "if a caller needs it, it is another member's name or another overload"),
    _p("misowned_member", "Members that belong to another class", "TWidget::set_sound_volume(int)", _NEVER,
       "placement"),
    _p("misplaced_unit", "Units filed in the wrong folder", "unk/TWidgetTimer.cpp, enemy/wolf/TWidget.cpp", _NEVER,
       "placement"),
    # assembly
    # an asm function whose body only includes its orig_asm/ listing is the rule's form, not inline assembly
    _p("inline_asm", "Inline assembly", "asm { ... }",
       r"\basm\s*\{|\b__asm__\b|\basm\s+[\w\s\*&:~<>,]+?\w+\s*\([^;{}]*\)\s*\{(?!\s*#\s*include\s*\"\"\s*\})",
       "asm"),
    # a fused multiply-add rounds once; only the intrinsic or a FUSED_ macro says where, so every compiler does the
    # same. A region kept for CW's literal order spells its fused operations with fused.h's macros (tools/fused_marks.py
    # proves each object's fused instructions are all spelled); a region that spells none is the debt.
    _p("fp_contract", "Contracted float math", "#pragma fp_contract on with no FUSED_ macro",
       _NEVER, "asm",
       fix="write each fused multiply-add as __fmadds/__fmsubs/__fnmadds/__fnmsubs (__fmadd etc. in double) and drop "
           "the pragma; where only contraction matches (literal order), keep the pragma and spell each fused "
           "operation with a FUSED_ macro from fused.h; configure.py refuses -fp_contract on"),
    # enum states and events
    _p("mixed_case_labels", "Bare numbers among a switch's enumerators", "case ENEMY_STATE_UPDATE: ... case 2:",
       _NEVER, "names",
       fix="write the enumerator that holds the number, `case ENEMY_STATE_PAD_DECIDE:`; a value the enum lacks gets "
           "an enumerator named for what sends or sets it; a value nothing sends stays a number only when its "
           "empty case shapes the switch (LITERAL_LABELS_KEPT, with the reason)"),
    _p("literal_state_use", "States written as numbers", "transition_enemy_state(4); if (this->mode == 2) with "
       "enum TObjEneX_state declared", _NEVER, "names",
       fix="write the enumerator of the class's state enum that holds the value, `transition_enemy_state("
           "SINOW_ZOA_STATE_REVEAL)`; a count bound (`mode >= NPC_STATE_COUNT`) keeps its compare as CW emits it"),
    _p("tool_hash_typedef", "Types named after a hash", "typedef void (*RecoveredCallback_1268626c296b)(void *);",
       r"\b(?:Recovered\w*_[0-9a-f]{8,}|[A-Za-z]\w*_(?=[0-9a-f]*[a-f])(?=[0-9a-f]*\d)[0-9a-f]{12,})\b", "names",
       fix="name the type for what it holds, `typedef void (*AhxNotifyCallback)(void *);`, or declare the object with "
           "its type spelled out where only one object has it"),
    _p("addr_arrow", "Members reached through the object's own address", "(&fade)->start(); &(&state)->keyboard",
       r"(?<![\w>)\]])\(\s*&\s*[A-Za-z_][\w.]*(?:\[[^\]\n]*\])*\s*\)\s*->", "decompiler", needle=r"\(\s*&",
       fix="use the member on the object itself, `fade.start();`, `&state.keyboard`"),
)
BY_KEY = {p.key: p for p in CATALOG}

# Members written in the wrong class, read from the class declarations (not counted in the debt total).
OWNERSHIP = {   # key -> (name, example)
    "this_cast": ("Casts of this to an unrelated class", "((TObjPlayer *)this)->f()"),
    "subobject_call": ("Own member called on a sub-object", "TEnemy__f((char *)this + 0x3C)"),
}
STALE_FORCE_ACTIVE = "force_active and extract entries the change left naming no symbol in symbols.txt"
# Addresses in comments count when they fall in the executable's image (PsoV3.dol: its first section to the
# end of .bss); other 0x8xxxxxxx values (masks, OS globals, heap addresses) are not code or data addresses.
IMAGE = (0x8000C000, 0x805E1224)


# --- C/C++ text helpers -----------------------------------------------------------------------------------------

_BLANK = re.compile(r'R"(?P<d>[^ ()\\\t\r\n]{0,16})\(.*?\)(?P=d)"|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|'
                    r'//[^\n]*|/\*.*?\*/|^[ \t]*#(?:[^\n]*\\\n)*[^\n]*', re.S | re.M)
_COMMENT_OR_STRING = re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"', re.S)


def blank(text: str) -> str:
    """text with comments, literals and preprocessor lines replaced by spaces, and C++ casts spelled as C casts
    (c_casts); length and newlines kept."""
    return c_casts(_BLANK.sub(lambda m: re.sub(r"[^\n]", " ", m[0]), text), pad=True)


def blank_comments(text: str) -> str:
    """Comments dropped, string literals emptied and C++ casts spelled as C casts (c_casts), so documentation of
    a pattern is not the pattern and a cast is one shape; every line kept in place (for line numbers)."""
    return c_casts(_COMMENT_OR_STRING.sub(lambda m: "\n" * m[0].count("\n") if m[0][0] == "/" else '""', text))


_CXX_CAST = re.compile(r"\b(?:reinterpret|static|const|dynamic)_cast\s*<")
_POSTFIX_NEXT = re.compile(r"\s*(?:->|\.(?!\.)|\[|\(|\+\+|--)")


def c_casts(code: str, pad: bool = False) -> str:
    """Each `reinterpret_cast<T>(e)` (and static_, const_, dynamic_) spelled as the C cast `(T)e` would be written:
    the operand in parentheses only when it has an operator, the whole in parentheses only when a postfix operator
    follows. A respelled cast then reads, and is reported, the same as the C cast. Newlines are kept (after the
    cast); with pad, spaces after it keep the length too. Innermost first: the rightmost cast has no cast inside
    it, and a rewrite keeps every offset before it."""
    if "_cast" not in code:
        return code
    for match in reversed(list(_CXX_CAST.finditer(code))):
        depth, at = 1, match.end()
        while at < len(code) and depth:
            c = code[at]
            depth += c == "<"
            depth -= c == ">" and code[at - 1] != "-"
            if c in ";{}":
                break
            at += 1
        if depth:
            continue
        kind = code[match.end():at - 1]
        while at < len(code) and code[at] in " \t\n":
            at += 1
        if at >= len(code) or code[at] != "(":
            continue
        end = _parenthesis(code, at)
        if end is None:
            continue
        operand = code[at + 1:end]
        spelled = "(" + " ".join(kind.split()) + ")" + (operand if _bare_operand(operand) else "(" + operand + ")")
        if _POSTFIX_NEXT.match(code, end + 1) or code[:match.start()].rstrip().endswith("sizeof"):
            spelled = "(" + spelled + ")"
        span = code[match.start():end + 1]
        lines = span.count("\n") - operand.count("\n")   # newlines outside the operand
        spaces = len(span) - len(spelled) - lines if pad else 0
        if spaces < 0:
            continue
        code = code[:match.start()] + spelled + "\n" * lines + " " * spaces + code[end + 1:]
    return code


def _bare_operand(operand: str) -> bool:
    """Whether a cast operand needs no parentheses: unary prefixes, then a name, number or parenthesised group with
    only member access, calls and indexing after it (no binary operator at the top level)."""
    code = operand.strip().lstrip("&*!~- \t\n")
    at = 0
    if not code:
        return False
    while at < len(code):
        c = code[at]
        if c in "([":
            close = _closing(code, at)
            if close is None:
                return False
            at = close + 1
        elif c.isalnum() or c in "_. \t\n\"":
            at += 1
        elif code.startswith("->", at) or code.startswith("::", at):
            at += 2
        else:
            return False
    return True


def _closing(code: str, at: int) -> int | None:
    """The offset of the bracket closing the `(` or `[` at `at`, or None."""
    depth = 0
    for index in range(at, len(code)):
        c = code[index]
        depth += c in "(["
        depth -= c in ")]"
        if not depth:
            return index
    return None


def _parenthesis(code: str, at: int) -> int | None:
    """The offset of the `)` matching the `(` at `at`, or None (unbalanced before a `;`, `{` or `}`)."""
    depth = 0
    for index in range(at, len(code)):
        c = code[index]
        if c == "(":
            depth += 1
        elif c == ")":
            depth -= 1
            if not depth:
                return index
        elif c in ";{}":
            return None
    return None


def _line_index(code: str):
    starts = [0, *itertools.accumulate(len(line) + 1 for line in code.split("\n"))]
    return lambda offset: bisect.bisect_right(starts, offset)   # 1-based line of an offset


_BRACE = re.compile(r"[{}]")


def _matching(code: str, at: int) -> int:
    """Offset of the brace closing the one at `at` (or the end of the text)."""
    depth = 0
    for match in _BRACE.finditer(code, at):
        depth += 1 if match[0] == "{" else -1
        if depth == 0:
            return match.start()
    return len(code)


_ACCESS = re.compile(r"^\s*(?:(?:public|private|protected)\s*:(?!:)\s*)+")
_TEMPLATE = re.compile(r"\btemplate\s*<")
_OPERATOR = re.compile(r"\boperator\s*(?:\(\s*\)|\[\s*\]|[^\s(]+)")
_NOT_A_NAME = {"decltype", "noexcept", "__attribute__", "alignas", "__declspec", "throw", "requires", "sizeof",
               "if", "for", "while", "switch", "return", "catch", "void", "int", "char", "bool", "float", "double",
               "auto", "const", "unsigned", "signed", "long", "short"}
_CLASS_HEAD = re.compile(r"\b(?:class|struct|union)\b(?:\s+(?:\[\[[^\]]*\]\]\s*|alignas\s*\([^)]*\)\s*)*"
                         r"(?P<name>[A-Za-z_][\w:]*))?\s*(?:final\s*)?(?::(?!:)[^{;]*)?$")
_NAME_BEFORE = re.compile(r"((?:[A-Za-z_]\w*\s*(?:<[^<>(){};]*>)?\s*::\s*)*~?[A-Za-z_]\w*)\s*$")


@dataclass(frozen=True)
class Definition:
    name: str     # as spelled in the declarator: helper, Class::method
    scope: str    # enclosing namespaces and classes joined by ::
    in_class: bool
    open: int     # offset of the body's opening brace (a prototype's `;`)
    end: int      # offset of its closing brace (a prototype's `;`)
    params: tuple[int, int] = (0, 0)   # offsets of the parameter list's parentheses

    @property
    def owner(self) -> str | None:
        """The class a member belongs to (None for a free function)."""
        qualified = f"{self.scope}::{self.name}" if self.scope else self.name
        parts = [re.sub(r"<.*", "", p) for p in qualified.split("::")]
        return parts[-2] if len(parts) > 1 else None


def _strip_angles(text: str, at: int) -> int:
    depth = 0
    for index in range(at, len(text)):
        if text[index] == "<":
            depth += 1
        elif text[index] == ">":
            depth -= 1
            if depth == 0:
                return index + 1
        elif text[index] in "{};":
            break
    return at + 1


def _clean_head(head: str) -> str:
    out = head
    for match in _TEMPLATE.finditer(head):
        stop = _strip_angles(head, match.end() - 1)
        out = out[:match.start()] + " " * (stop - match.start()) + out[stop:]
    return _OPERATOR.sub(lambda m: "operator" + "_" * (len(m[0]) - 8), out)


def _groups(head: str) -> list[tuple[int, int]]:
    out, depth, start = [], 0, 0
    for index, char in enumerate(head):
        if char == "(":
            if depth == 0:
                start = index
            depth += 1
        elif char == ")" and depth:
            depth -= 1
            if depth == 0:
                out.append((start, index))
    return out


def _declarator(head: str) -> tuple[int, int, int] | None:
    """(name start, params open, params close) when head declares a function, else None."""
    clean = _clean_head(head)
    groups = _groups(clean)
    if not groups:
        return None
    colon = next((m.start() for m in re.finditer(r"(?<!:):(?!:)", clean) if m.start() > groups[0][1]), None)
    candidates = []
    for open_, close in groups:
        if colon is not None and open_ > colon:
            break
        found = _NAME_BEFORE.search(clean[:open_])
        if found and found[1].split("::")[-1].strip().lstrip("~") not in _NOT_A_NAME:
            candidates.append((found.start(1), open_, close))
    if not candidates:
        return None
    name, open_, close = candidates[-1]
    depth = 0
    for char in clean[:name]:
        depth += char == "<"
        depth -= char == ">" and depth > 0
        if char == "=" and depth == 0:
            return None
    after, depth = clean[close + 1:], 0
    for index, char in enumerate(after):
        depth += char == "("
        depth -= char == ")" and depth > 0
        if char == "=" and depth == 0 and after[index - 1:index] not in ("=", "<", ">", "!") \
                and after[index + 1:index + 2] != "=":
            return None
    return name, open_, close


def definitions(code: str, prototypes: list[Definition] | None = None) -> list[Definition]:
    """Every function definition in blanked C/C++ source, in file order (bodies are not entered). Function
    declarations ending in `;` are added to `prototypes` when it is given."""
    out: list[Definition] = []
    scopes: list[tuple[str, str]] = []
    head_start = position = 0
    structure = re.compile(r"[{};]")
    while True:
        match = structure.search(code, position)
        if match is None:
            break
        at, char = match.start(), match[0]
        if char == "}" or (char == ";" and (prototypes is None or "(" not in code[head_start:at])):
            if char == "}" and scopes:
                scopes.pop()
            head_start = position = at + 1
            continue
        raw = code[head_start:at]
        access = _ACCESS.match(raw)
        offset = head_start + (access.end() if access else 0)
        head = code[offset:at]
        if char == ";":
            found = _declarator(head)
            if found:
                prototypes.append(Definition(re.sub(r"\s+", "", head[found[0]:found[1]]),
                                             "::".join(n for _, n in scopes if n),
                                             bool(scopes) and scopes[-1][0] == "class", at, at,
                                             (offset + found[1], offset + found[2])))
            head_start = position = at + 1
            continue
        clean = _clean_head(head)
        if re.search(r"\benum\b", clean):
            position = head_start = _matching(code, at) + 1
            continue
        klass = _CLASS_HEAD.search(clean)
        if klass and "=" not in clean[:klass.start()]:
            scopes.append(("class", (klass["name"] or "").rsplit("::", 1)[-1]))
            head_start = position = at + 1
            continue
        found = _declarator(head) if "(" in head else None
        if found and re.search(r"(?<!:):(?!:)", clean[found[2]:]) and re.search(r"[\w>]\s*$", head):
            position = _matching(code, at) + 1   # `member{value}` inside a constructor's initializer list
            continue
        if found:
            name_at, open_, close = found
            end = _matching(code, at)
            out.append(Definition(re.sub(r"\s+", "", head[name_at:open_]), "::".join(n for _, n in scopes if n),
                                  bool(scopes) and scopes[-1][0] == "class", at, end,
                                  (offset + open_, offset + close)))
            head_start = position = end + 1
            continue
        if "(" not in clean and re.search(r"\bnamespace\b", clean):
            name = re.search(r"\bnamespace\s+([\w:]*)", clean)
            scopes.append(("namespace", name[1] if name else ""))
        elif re.fullmatch(r"\s*extern\s*", clean):   # extern "C" { (the string is blanked)
            scopes.append(("extern", ""))
        else:
            position = head_start = _matching(code, at) + 1
            continue
        head_start = position = at + 1
    return out


# --- extern "C" debt (as zkit's quality judges it) --------------------------------------------------------------

_EXTERN_C = re.compile(_EXTERN_PATTERN + r"\s*")
_EXTERN_CXX = re.compile(r'extern\s+"C\+\+"')   # C++ linkage again inside an extern "C" block
_ATTRIBUTE = re.compile(r"\b(?:__declspec|__attribute__|alignas)\s*\(")
_NOT_DECLARED = re.compile(r"\s*(?:typedef|using|template|static_assert|namespace|extern\s*$)\b|"
                           r"\s*(?:struct|class|union|enum)\s+\w+\s*$")
_IDENTIFIER = re.compile(r"[A-Za-z_]\w*")
_C_KEYWORDS = {"const", "volatile", "static", "extern", "inline", "unsigned", "signed", "struct", "class", "union",
               "enum", "register", "restrict", "__restrict"}


def _top_level(text: str, char: str) -> list[int]:
    out, depth = [], 0
    for index, c in enumerate(text):
        if c in "([{":
            depth += 1
        elif c in ")]}":
            depth -= depth > 0
        elif c == char and depth == 0 and not (char == "=" and (text[index + 1:index + 2] == "="
                                                                or text[index - 1:index] in ("=", "!", "<", ">"))):
            out.append(index)
    return out


def _declared(declarator: str) -> tuple[str, bool] | None:
    pointer = re.match(r"[^(]*\(\s*[*&]+\s*(?:const\s+)?([A-Za-z_]\w*)\s*\)", declarator)
    if pointer:
        return pointer[1], False
    opens = [i for i in range(len(declarator)) if declarator[i] == "(" and not _top_level(declarator[:i], "(")]
    if opens:
        name = re.search(r"([A-Za-z_]\w*)\s*$", declarator[:opens[0]])
        return (name[1], True) if name and name[1] not in _C_KEYWORDS else None
    names = [n for n in _IDENTIFIER.findall(re.sub(r"\[[^\]]*\]", " ", declarator)) if n not in _C_KEYWORDS]
    return (names[-1], False) if len(names) > 1 else None


def _drop_attributes(head: str) -> str:
    for attribute in list(_ATTRIBUTE.finditer(head)):
        depth, index = 0, attribute.end() - 1
        while index < len(head):
            depth += head[index] == "("
            depth -= head[index] == ")"
            if depth == 0:
                break
            index += 1
        head = head[:attribute.start()] + " " * (index + 1 - attribute.start()) + head[index + 1:]
    return head


_PUNCTUATION = re.compile(r"[()\[\]{;]")
# an old-style (K&R) C definition head: `T f(a, b) int a; char *b; {`: its parameter declarations end in `;`
_KR_HEAD = re.compile(r"\s*[A-Za-z_][\w\s*]*?\b[A-Za-z_]\w*\s*\(\s*[A-Za-z_]\w*(?:\s*,\s*[A-Za-z_]\w*)*\s*\)"
                      r"\s*(?!(?:const|volatile|throw|noexcept|override|final|__attribute__|asm|__asm__)\b)[A-Za-z_]")


def _items(code: str, start: int, stop: int, single: bool) -> list[tuple[int, int, bool]]:
    out, begin, index, depth = [], start, start, 0
    while index < stop:
        found = _PUNCTUATION.search(code, index, stop)
        if found is None:
            break
        index, c = found.start(), found[0]
        if c in "([":
            depth += 1
        elif c in ")]":
            depth -= depth > 0
        elif c == "{" and depth == 0:
            close = _matching(code, index)
            head = code[begin:index]
            if _top_level(head, "=") or "(" not in head:
                index = close + 1
                continue
            out.append((begin, close + 1, True))
            begin = index = close + 1
            if single:
                break
            continue
        elif c == ";" and depth == 0:
            out.append((begin, index, False))
            begin = index + 1
            if single:
                break
        index += 1
    return out


def _extern_c_heads(text: str, code: str) -> Iterator[tuple[int, str, bool, bool]]:
    """(offset, head, has a body, in an `extern "C" {` block) of each declaration under `extern "C"`."""
    for match in _EXTERN_C.finditer(text):
        if code[match.start():match.start() + 6] != "extern":   # in a comment or a string
            continue
        at = match.end()
        block = code[at:at + 1] == "{"
        stop = _matching(code, at) if block else len(code)
        for begin, end, body in _items(code, at + 1 if block else at, stop, single=not block):
            head = _drop_attributes(code[begin:end].split("{", 1)[0] if body else code[begin:end])
            if head.strip() and not _NOT_DECLARED.match(head):
                yield begin + len(head) - len(head.lstrip()), head, body, block


def _declarators(head: str) -> list[str]:
    """The pieces of a declaration between its top-level commas."""
    commas = _top_level(head, ",")
    return [head[a:b] for a, b in zip([0, *(i + 1 for i in commas)], [*commas, len(head)])]


def extern_c_debt(text: str, code: str, defs: list[Definition] | None = None) -> list[tuple[int, str]]:
    """(1-based line, name) of each `extern "C"` that is linkage debt in a source file: a declaration of a name
    the file does not define (a call-site prototype that belongs in the owner's header), or a C name given to a
    hand-mangled C++ spelling. A definition under `extern "C"` gives what the file owns its C name and is fine."""
    line = _line_index(code)
    mangled = [p.regex for p in CATALOG if p.key.startswith("mangled_")]
    defined, declared, debt = set(), [], []
    for lead, head, body, block in _extern_c_heads(text, code):
        initialized = bool(_top_level(head, "="))
        extern = bool(re.match(r"\s*extern\b", head))
        for piece in (head.split("=", 1)[0],) if initialized else _declarators(head):
            found = _declared(piece)
            if found is None:
                continue
            name, function = found
            if any(r.fullmatch(name) for r in mangled):
                debt.append((line(lead), name))
            elif body or initialized or (block and not extern and not function):
                defined.add(name)
            else:
                declared.append((line(lead), name))
    if declared:
        inside = []
        for definition in definitions(code) if defs is None else defs:
            defined.add(definition.name.split("::")[-1])
            inside.append((definition.open, definition.end))
        for found in re.finditer(r"\b([A-Za-z_]\w*)\s*(?:\[[^\]\n]*\]\s*)*=(?!=)", code):
            if not any(a < found.start() < b for a, b in inside):
                defined.add(found[1])
        debt += [(where, name) for where, name in declared if name not in defined]
    return sorted(debt)


def extern_c_functions(text: str, code: str) -> list[tuple[int, str]]:
    """(1-based line, name) of each function a header declares under `extern "C"` (header_extern_c judges them
    against the unit that defines each: C linkage is right for a C unit's functions, not a C++ unit's)."""
    line, out = None, []
    for lead, head, body, _ in _extern_c_heads(text, code):
        if body or _top_level(head, "="):
            continue
        for piece in _declarators(head):
            found = _declared(piece)
            if found and found[1]:
                line = line or _line_index(code)
                out.append((line(lead), found[0]))
    return out


def extern_c_definitions(text: str) -> set[str]:
    """Names of the functions a source file defines under `extern "C"` (a block or a prefix): they have C linkage
    whatever the file's suffix."""
    if "extern" not in text:
        return set()
    out = set()
    for _, head, body, _ in _extern_c_heads(text, blank(text)):
        found = _declared(head) if body else None
        if found and found[1]:
            out.add(found[0])
    return out


# --- declarations, comments and literals ---------------------------------------------------------------------------

_MACRO_NAME = re.compile(r"[A-Z][A-Z0-9_]*")   # MACRO(...) at file scope is an invocation, not a prototype


def _file_scope(text: str, code: str, start: int, stop: int, under_c: bool,
                out: list[tuple[int, int, bool, bool]]) -> None:
    """(begin, end, has a body, under extern "C") of each declaration and definition at file scope, inside
    namespaces and extern "C" blocks too. A class body or an initializer stays part of its declaration."""
    begin = index = start
    depth = 0
    while index < stop:
        found = _PUNCTUATION.search(code, index, stop)
        if found is None:
            break
        at, c = found.start(), found[0]
        index = at + 1
        if c in "([":
            depth += 1
        elif c in ")]":
            depth -= depth > 0
        elif depth:
            continue
        elif c == ";":
            if _KR_HEAD.match(code[:at], begin):   # a K&R definition's parameter declarations
                continue
            out.append((begin, at, False, under_c))
            begin = index
        else:
            close = _matching(code, at)
            head = code[begin:at]
            lead = begin + len(head) - len(head.lstrip())
            if re.fullmatch(r"\s*extern\s*", head):   # extern "C" { (its string blanked)
                _file_scope(text, code, at + 1, close, under_c or bool(_EXTERN_C.match(text, lead)), out)
                begin = index = close + 1
            elif re.fullmatch(r"\s*(?:inline\s+)?namespace\b[\w\s:]*", head):
                _file_scope(text, code, at + 1, close, under_c, out)
                begin = index = close + 1
            elif _top_level(head, "=") or "(" not in head:
                index = close + 1
            else:
                out.append((begin, close + 1, True, under_c))
                begin = index = close + 1


def _unbraced(head: str) -> str:
    """head with every {...} (a class body, an initializer) replaced by spaces."""
    out, depth = [], 0
    for c in head:
        depth += c == "{"
        out.append(" " if depth else c)
        depth -= c == "}" and depth > 0
    return "".join(out)


def local_decl_debt(text: str, code: str, defs: list[Definition]) -> tuple[list[tuple[int, str]], set[str]]:
    """(1-based line, declaration) of each prototype or `extern` at file scope of a source file, outside
    `extern "C"` (extern_c judges those), that names nothing the file defines: it belongs in the header of the
    file that defines it, which this file should include. Also the names the file defines (its functions and its
    data at file scope)."""
    items: list[tuple[int, int, bool, bool]] = []
    _file_scope(text, code, 0, len(code), False, items)
    defined = {d.name.split("::")[-1] for d in defs}
    declared = []
    for begin, end, body, under_c in items:
        if body:
            continue
        head = _unbraced(_drop_attributes(code[begin:end]))
        lead = begin + len(head) - len(head.lstrip())
        if not head.strip() or _NOT_DECLARED.match(head):
            continue
        single_c = bool(_EXTERN_C.match(text, lead))
        extern = bool(re.match(r"\s*extern\b", head))
        internal = bool(re.match(r"\s*(?:static|inline)\b", head))
        commas = _top_level(head, ",")
        for a, b in zip([0, *(i + 1 for i in commas)], [*commas, len(head)]):
            piece = head[a:b]
            initialized = _top_level(piece, "=")
            found = _declared(piece[:initialized[0]] if initialized else piece)
            if found is None or found[0] in _NOT_A_NAME or _MACRO_NAME.fullmatch(found[0]):
                continue
            name, function = found
            if initialized or not (function or extern):
                defined.add(name)
            elif not (under_c or single_c or (function and internal)):
                declared.append((lead, name, " ".join(head.split())[:80]))
    if not declared:
        return [], defined
    line = _line_index(code)
    return [(line(lead), found) for lead, name, found in declared if name not in defined], defined


_LITERAL_OR_COMMENT = re.compile(r'R"(?P<d>[^ ()\\\t\r\n]{0,16})\(.*?\)(?P=d)"|"(?:\\.|[^"\\\n])*"|'
                                 r"'(?:\\.|[^'\\\n])*'|//[^\n]*|/\*.*?\*/", re.S)
_ADDRESS = re.compile(r"\b(?:0[xX])?(8[0-5][0-9A-Fa-f]{6})\b")
_COMMENT_PLACEHOLDER = re.compile(r"\b(?:fn|lbl|sub|FUN|DAT|func|loc)_[0-9A-Fa-f]{6,8}\b|\w__sub_[0-9A-Fa-f]{6,8}\b")


def address_comments(text: str) -> list[tuple[int, str]]:
    """(1-based line, comment) of each comment that names an address in the executable's image or a placeholder
    name (fn_80123456): where code came from belongs in history, what it is belongs in its name."""
    out, line = [], None
    for match in _LITERAL_OR_COMMENT.finditer(text):
        if match[0][0] != "/":
            continue
        address = next((a for a in _ADDRESS.finditer(match[0]) if IMAGE[0] <= int(a[1], 16) < IMAGE[1]), None)
        placeholder = _COMMENT_PLACEHOLDER.search(match[0])
        if address or placeholder:
            line = line or _line_index(text)
            at = min(m.start() for m in (address, placeholder) if m)
            out.append((line(match.start() + at), " ".join(match[0].split())[:80]))
    return out


_FP_CONTRACT = re.compile(r"^[ \t]*#[ \t]*pragma[ \t]+fp_contract\b[ \t]*(\w*)", re.M)
_FUSED_INLINE = re.compile(r"\b(\w+)\s*\([^();{}]*\)\s*(?:const\s*)?\{[^{}]*\bFUSED_\w+\s*\(")


def fp_contract_regions(rel: str, blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, pragma) of each `#pragma fp_contract on` whose region (to the next fp_contract pragma or the end of the
    file) spells no fused operation: no FUSED_ macro and no call to an inline that a directly included header spells
    with one. A region with no code after it covers the static initialisers (CW compiles them at the end of the
    file), so the whole file's FUSED_ macros count for it."""
    kept = blanked.kept()
    if "fp_contract" not in kept:
        return []
    pragmas = list(_FP_CONTRACT.finditer(kept))
    inlines = _fused_inlines(rel, blanked.text)   # kept() blanks the include paths
    spelled = re.compile(r"\bFUSED_\w+\s*\(" + "".join(r"|\b%s\s*\(" % n for n in inlines))
    line, out = _line_index(kept), []
    for i, m in enumerate(pragmas):
        end = pragmas[i + 1].start() if i + 1 < len(pragmas) else len(kept)
        start = 0 if not kept[m.end():end].strip() else m.end()
        if m[1] not in ("off", "reset") and not spelled.search(kept, start, end):
            out.append((line(m.start()), _normal(m[0])))
    return out


def _fused_inlines(rel: str, text: str) -> list[str]:
    """Names of the functions that the file's directly included "..." headers define with a FUSED_ macro."""
    names = set()
    for inc in re.findall(r'^[ \t]*#[ \t]*include[ \t]+"([^"]+)"', text, re.M):
        header = next((d / inc for d in ((ROOT / rel).parent, ROOT / "include") if (d / inc).is_file()), None)
        body = header.read_text(encoding="utf-8", errors="replace") if header else ""
        names.update(m[1] for m in _FUSED_INLINE.finditer(body))
    return sorted(names)


def string_casts(text: str) -> list[tuple[int, str]]:
    """(1-based line, cast with its literal) of each string literal cast to an integer type. Read on the text with
    comments and the insides of literals blanked (offsets kept), so `"(u32)"` inside a string is no cast."""
    if '"' not in text:
        return []
    kept = _LITERAL_OR_COMMENT.sub(lambda m: re.sub(r"[^\n]", " ", m[0]) if m[0][0] == "/" else
                                   m[0][0] + re.sub(r"[^\n]", " ", m[0][1:-1]) + m[0][-1], text)
    found = list(BY_KEY["string_cast"].regex.finditer(kept))
    if not found:
        return []
    line = _line_index(kept)
    return [(line(m.start()), " ".join((_STRING_CAST.match(text, m.start()) or m)[0].split())[:80]) for m in found]


_STRING_CAST = re.compile(BY_KEY["string_cast"].regex.pattern + r'(?:\\.|[^"\\\n])*"')   # with the literal
_UNIT_ADDRESS = re.compile(r"_(8[0-5][0-9A-Fa-f]{6})")


def address_unit(rel: str) -> list[tuple[int, str]]:
    """A source file named after an address in the image: a fragment that is not in its real unit yet."""
    path = Path(rel)
    if any(IMAGE[0] <= int(m[1], 16) < IMAGE[1] for m in _UNIT_ADDRESS.finditer(path.stem)):
        return [(1, path.name)]
    return []


_UNIT_SUFFIXES = {".c", ".cc", ".cp", ".cpp", ".cxx"}


def misplaced_units(paths: Iterable[str]) -> dict[str, list[Finding]]:
    """misplaced_unit by file: a unit in a folder named unk (not sorted yet) and a header there that no unit is
    named after, a unit whose header (the one header with its name) is in another folder, and a unit named as a
    part of a family (Family_Part, or FamilyPart where the family name has two words or more) whose family unit is
    in another folder that is not a parent of this one. Folders are compared under src/ and include/, which mirror
    each other, as do a middleware library's middleware/<library>/src/ and middleware/<library>/include/<library>/."""
    paths = list(paths)

    def folder(rel: str) -> str:
        parts = Path(rel).parent.parts
        if parts[0] == "middleware" and len(parts) >= 3:
            return "/".join(parts[1:2] + parts[3:]) if parts[2] == "src" else "/".join(parts[3:])
        return "/".join(parts[1:])
    units = [rel for rel in paths if Path(rel).suffix.lower() in _UNIT_SUFFIXES]
    headers = collections.defaultdict(list)
    for rel in paths:
        if Path(rel).suffix.lower() in HEADER_SUFFIXES:
            headers[Path(rel).stem].append(rel)
    families = collections.defaultdict(set)
    for rel in units:
        families[Path(rel).stem].add(folder(rel))
    out = collections.defaultdict(list)
    for stem, found in headers.items():   # a header no unit is named after counts on its own (one move fixes both)
        for rel in found:
            if "unk" in Path(rel).parts and stem not in families:
                out[rel].append(Finding("misplaced_unit", f"{Path(rel).name} (in unk)", 1))
    for rel in units:
        here, stem, name = folder(rel), Path(rel).stem, Path(rel).name
        own = headers.get(stem, [])
        if "unk" in Path(rel).parts:
            out[rel].append(Finding("misplaced_unit", f"{name} (in unk)", 1))
        elif len(own) == 1 and folder(own[0]) != here:
            out[rel].append(Finding("misplaced_unit", f"{name} (header in {folder(own[0])})", 1))
        elif family := _family(stem, families):
            if here not in families[family] and not any(here.startswith(f + "/") for f in families[family]):
                out[rel].append(Finding("misplaced_unit", f"{name} ({family} in {min(families[family])})", 1))
    return out


def _family(stem: str, families: Container[str]) -> str | None:
    """The longest unit name that stem extends at a word boundary (Family_Part, FamilyPart), when it has two words
    or more after a class prefix T."""
    for cut in range(len(stem) - 1, 2, -1):
        if not (stem[cut] == "_" or (stem[cut].isupper() and stem[cut - 1].islower())):
            continue
        family = stem[:cut]
        if len(re.findall(r"[A-Z][a-z0-9]+", family[1:] if family.startswith("T") else family)) < 2:
            return None
        if family in families:
            return family
    return None


_CLASS_BODY = re.compile(r"\b(typedef\s+)?(class|struct|union)\b\s*(?:([A-Za-z_]\w*)\s*)?(?:final\s*)?"
                         r"(?::(?!:)\s*[^{};]*)?\{")


def class_bodies(code: str) -> list[tuple[int, str, str]]:
    """(offset, keyword, name) of each class body not nested in another one, named by its tag or, for an
    anonymous one, by its typedef. Anonymous bodies without a typedef (the type of one variable) are skipped."""
    out, outer_end = [], -1
    for match in _CLASS_BODY.finditer(code):
        brace = match.end() - 1
        if brace < outer_end or code[max(0, match.start() - 12):match.start()].rstrip().endswith("enum"):
            continue
        outer_end = _matching(code, brace)
        name = match[3]
        if not name and match[1]:
            typedef = re.match(r"\s*([A-Za-z_]\w*)\s*[;,\[]", code[outer_end + 1:outer_end + 200])
            name = typedef and typedef[1]
        if name:
            out.append((match.start(), match[2], name))
    return out


_TEMPLATE_CLASS = re.compile(r"\btemplate\s*<[^{};]*>\s*(?:class|struct|union)\s+([A-Za-z_]\w*)")
_MEMBER_NOT_COUNTED = re.compile(r"\b(?:virtual|friend|operator|template|typedef|using)\b")
_STATIC_DATA = re.compile(r"^static\s+(?!_assert\b)([^=(){}]*?)([A-Za-z_]\w*)\s*(?:\[[^\]]*\]\s*)*$")
_QUALIFIED_NAME = re.compile(r"\b([A-Za-z_]\w*)\s*(?:<[^<>(){};]*>)?\s*::\s*([A-Za-z_]\w*)\b")


def member_facts(blanked: "_Blanked") -> tuple[list, set]:
    """(declared, defined): declared is (class, name, static, line) of each member function a class body declares
    without a body, `static void f(int);`, `void g() const;`, and of each static data member, `static u8 t[4];`;
    defined is the (class, name) pairs the file defines or names as Class::name. Constructors, destructors,
    operators, virtuals, friends, templates' members and in-class-initialized constants are left out."""
    code = blanked()
    if not _HAS_CLASS.search(code) and "::" not in code:
        return [], set()
    templates = set(_TEMPLATE_CLASS.findall(code))
    declared, defined = [], set()
    for d in blanked.defs():
        owner, name = d.owner, d.name.split("::")[-1]
        if d.in_class and d.scope:
            defined.add((d.scope.split("::")[-1], name))
        elif owner:
            defined.add((owner, name))
    defined.update(_QUALIFIED_NAME.findall(code))
    for d in blanked.prototypes():
        if not d.in_class or not d.scope:
            continue
        owner, name = d.scope.split("::")[-1], d.name.split("::")[-1]
        if owner in templates or name.lstrip("~") == owner or "::" in d.name or name.startswith("~"):
            continue
        if code[d.params[0] + 1:d.params[1]].lstrip()[:1] in ("*", "&") or \
                code[d.params[1] + 1:d.params[1] + 64].lstrip()[:1] in ("(", "["):
            continue   # a pointer declarator, `f32 (*joint)[4];`, `const f32 (*matrix())[4];`
        start = max(code.rfind(mark, 0, d.params[0]) for mark in ";{}") + 1
        head = code[start:d.params[0]]
        access = _ACCESS.match(head)
        head = head[access.end():] if access else head
        if _MEMBER_NOT_COUNTED.search(head) or not head.strip() or head.strip() == d.name:
            continue   # a macro call (no return type)
        declared.append((owner, name, bool(re.match(r"\s*static\b", head)), blanked.line(d.params[0])))
    if "static" in code:
        for offset, _, owner in blanked.bodies():
            if owner in templates:
                continue
            brace = code.find("{", offset)
            close = _matching(code, brace)
            at, start = brace + 1, brace + 1
            while True:
                mark = re.compile(r"[{};]").search(code, at, close)
                if mark is None:
                    break
                if mark[0] == "{":   # an inline body or a nested type, with its declarators up to the ;
                    at = _matching(code, mark.start()) + 1
                    if re.search(r"\b(?:class|struct|union|enum)\b|=", code[start:mark.start()]):
                        semi = code.find(";", at, close)
                        at = semi + 1 if semi >= 0 else close
                    start = at
                    continue
                if mark[0] == ";":
                    statement = code[start:mark.start()]
                    access = _ACCESS.match(statement)
                    statement = " ".join((statement[access.end():] if access else statement).split())
                    found = _STATIC_DATA.match(statement)
                    if found and not _MEMBER_NOT_COUNTED.search(statement) and "," not in statement:
                        declared.append((owner, found[2], True, blanked.line(mark.start())))
                at = start = mark.end()
    return declared, defined


def local_classes(rel: str, blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, class) of each class a C++ source file declares instead of a header. C files are left out: C code
    keeps a struct only one file uses in that file."""
    if Path(rel).suffix.lower() not in CPP_SUFFIXES:
        return []
    return [(blanked.line(offset), f"{keyword} {name}") for offset, keyword, name in blanked.bodies()]


# --- slipped decompiler shapes -------------------------------------------------------------------------------

def _normal(found: str) -> str:
    return " ".join(found.split())[:80]


def _inside(spans: list[tuple[int, int]]):
    """offset -> whether it falls strictly inside one of the (sorted, disjoint) spans."""
    opens = [a for a, _ in spans]

    def test(offset: int) -> bool:
        index = bisect.bisect_left(opens, offset) - 1
        return index >= 0 and offset < spans[index][1]
    return test


def _outermost(spans: Iterable[tuple[int, int]]) -> list[tuple[int, int]]:
    """The spans not inside another, sorted."""
    out: list[tuple[int, int]] = []
    for a, b in sorted(spans):
        if not out or a >= out[-1][1]:
            out.append((a, b))
    return out


def _in_bodies(blanked: "_Blanked"):
    return _inside(_outermost((d.open, d.end) for d in blanked.defs()))


_ADDRESS_IDENT = re.compile(r"\b[A-Za-z_]\w*?_(8[0-5][0-9A-Fa-f]{6})(?![0-9A-Fa-f])\w*\b")
_ADDRESS_NAMED = ("data_label", "function_placeholder", "address_type", "address_in_name")


def address_idents(blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, identifier) of each identifier holding an address of the image that the address-named checks above
    (data, functions, types, names built on an address) do not count. Include guards (`..._H`) are skipped: they
    follow the header's name, which address_unit counts."""
    kept = blanked.kept()
    found = [m for m in _ADDRESS_IDENT.finditer(kept)
             if IMAGE[0] <= int(m[1], 16) < IMAGE[1] and not m[0].endswith(("_H", "_H_"))]
    if not found:
        return []
    spans = sorted(m.span() for key in _ADDRESS_NAMED for m in blanked.matches(BY_KEY[key]))
    ends = list(itertools.accumulate((b for _, b in spans), max))
    starts = [a for a, _ in spans]
    line = _line_index(kept)
    out = []
    for m in found:
        index = bisect.bisect_left(starts, m.end()) - 1   # spans starting before the match ends
        if index >= 0 and ends[index] > m.start():
            continue
        out.append((line(m.start()), m[0][:80]))
    return out


_PAD_ACCESS = re.compile(r"(?:->|\.)\s*(?:m_)?pad_?(?=[0-9A-Fa-f]*\d)[0-9A-Fa-f]{1,4}\b"
                         r"|(?<![\w.>])(?:m_)?pad_?(?=[0-9A-Fa-f]*\d)[0-9A-Fa-f]{1,4}\s*(?:\[[^\]]*\]\s*)*"
                         r"(?:[-+*/|&^]?=(?!=)|\+\+|--)")


def pad_accesses(blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, access) of each padding field a function body reads or writes: the field has a meaning."""
    code = blanked()
    found = list(_PAD_ACCESS.finditer(code)) if "pad" in code else []
    if not found:
        return []
    inside = _in_bodies(blanked)
    return [(blanked.line(m.start()), _normal(m[0])) for m in found if inside(m.start())]


_SELF_PARAM = re.compile(r"[(,]\s*(?:const\s+)?[A-Za-z_][\w:]*\s*\*\s*(?:const\s+)?self\s*[,)]"
                         r"|\b[A-Za-z_][\w:]*\s*\*\s*(?!" + _SELF_THIS + r")self\s*=(?!\s*" + _THIS_INIT + r")")


# (T *)value: a name or a member chain, bare or in parentheses, that is the whole operand (not called, indexed,
# followed by -> or ., or by pointer arithmetic)
_CAST_OF = re.compile(r"\(\s*(?:const\s+)?((?:(?:struct|class|union)\s+)?[A-Za-z_][\w:]*)\s*(\*+)\s*(?:const\s*)?\)\s*"
                      r"(\(\s*)?(?<![\w.>])((?>[A-Za-z_]\w*(?:\s*(?:->|\.)\s*[A-Za-z_]\w*)*))(?(3)\s*\))"
                      r"(?!\s*(?:[\w(\[.:]|->|[-+](?![-+=>])))")
_BYTE_POINTEE = {"void", "u8", "s8", "char", "uint8_t", "int8_t", "byte"}
_ADVANCE_OP = r"\s*(?:[-+]=|\+\+|--)"


def _advanced(code: str, value: str, start: int, stop: int) -> bool:
    """Whether code[start:stop] moves value (a name or member chain), or the name the chain starts from, by
    += -= ++ or --: after `d += 3`, (f32 *)d views the next block of a stream, not the same value again. A plain
    `=` does not count (`mat = body_material` and a second (s16 *)mat is the same view twice)."""
    names = {value, re.match(r"\w+", value)[0]}
    spelled = "|".join(r"\s*(?:->|\.)\s*".join(map(re.escape, re.split(r"->|\.", name))) for name in names)
    for match in re.finditer(r"(?<![\w.>])(?:(?:\+\+|--)\s*(?:" + spelled + r")\b(?!\s*(?:->|\.|\[))|(?:"
                             + spelled + r")" + _ADVANCE_OP + ")", code[start:stop]):
        before = code[start:start + match.start()].rstrip()
        if not before.endswith(("*", "->", ".")):
            return True
    return False


def repeat_casts(blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, cast) of each cast of one name or member chain to one pointer type that a function body makes more
    than once: the value is declared as one type and used as another. Casts of this (this_cast), to byte and void
    pointers (raw_offset and offset_cast count their arithmetic) and of call results are left out. Casts in two
    arms of one #if are alternatives, one of which compiles, not a repeat; so are two casts of a walker that moves
    between them (+= -= ++ --): each views the next block of a stream. A const_cast is not a view: it only takes
    the const off."""
    code = blanked()
    out = []
    arms = None

    def together(a: int, b: int) -> bool:
        nonlocal arms
        arms = arms or _conditional_arms(blanked.kept())
        apart = [(x, y) for x, y in zip(arms[blanked.line(a) - 1], arms[blanked.line(b) - 1]) if x != y]
        return not apart or apart[0][0][0] != apart[0][1][0]

    for start, stop in _outermost((d.open, d.end) for d in blanked.defs() if d.end > d.open):
        seen = collections.defaultdict(list)
        for match in _CAST_OF.finditer(code, start, stop):
            pointee = re.sub(r"\b(?:struct|class|union)\s+", "", match[1])
            value = re.sub(r"\s+", "", match[4])
            if blanked.text.startswith("const_cast", match.start()) or blanked.text.startswith("const_cast", match.start() - 1):
                continue   # only takes const off a const table (copy_xyz's src is not const in the original)
            if pointee not in _BYTE_POINTEE and not re.match(r"(?:this|NULL|nullptr)\b", value):
                seen[f"({pointee} {match[2]}){value}"].append((match.start(), value))
        for cast, found in seen.items():
            if len(found) < 2:
                continue
            for at, value in found:
                if any(other != at and together(at, other)
                       and not _advanced(code, value, min(at, other), max(at, other)) for other, _ in found):
                    out.append((blanked.line(at), cast))
    return sorted(out)


_TYPE_WORDS = r"(?:(?:unsigned|signed|long|short)\s+)*[A-Za-z_][\w:]*"
# a declaration of one variable: [qualifiers] type [*...] name, then = ; , ) or [
_VAR_DECL = re.compile(r"(?:(?<=[;{}(,])|^)\s*(?:(?:const|volatile|static|register|struct|class|union)\s+)*"
                       r"(" + _TYPE_WORDS + r")(\s+|\s*(?:\*\s*(?:const\b\s*)?)+)([A-Za-z_]\w*)\s*(?=[=;,)\[])", re.M)
_NOT_TYPE = {"return", "goto", "delete", "case", "else", "new", "throw", "typedef", "using", "namespace", "sizeof",
             "do", "if", "while", "for", "switch", "operator", "public", "private", "protected", "virtual", "inline",
             "friend", "template", "typename", "explicit", "default", "extern", "enum", "const", "volatile"}
# a block-scope array with no initializer: [volatile|register] type [*] name[N]...;
_LOCAL_ARRAY = re.compile(r"(?<=[;{}])\s*((?:(?:volatile|register|const)\s+)*(?:(?:struct|class|union)\s+)?("
                          + _TYPE_WORDS + r"))(?:\s+|\s*\*[\s*]*)([A-Za-z_]\w*)\s*(?:\[[^\]\[;={}]+\]\s*)+;")


def dummy_locals(blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, name) of each local array a function body declares and never names again: stack space that only
    moves the other locals' offsets (a matching artefact). The space usually belongs to a real local: a struct the
    code passes by address, or a buffer of a type whose size is wrong. Members of a class defined in the body are
    not locals."""
    code = blanked()
    out = []
    for start, stop in _outermost((d.open, d.end) for d in blanked.defs() if d.end > d.open):
        for match in _LOCAL_ARRAY.finditer(code, start, stop):
            if re.sub(r"\s+", " ", match[2]).split()[-1] in _NOT_TYPE:
                continue
            depth, at = 0, match.start()
            while at > start:   # the brace that opens the declaration's block: a class body is not a block
                at -= 1
                if code[at] == "}":
                    depth += 1
                elif code[at] == "{":
                    if depth == 0:
                        break
                    depth -= 1
            if re.search(r"\b(?:struct|class|union|enum)\b[^;{}()]*$", code[max(start, at - 200):at]):
                continue
            name = match[3]
            uses = re.findall(r"(?<![\w.>])" + re.escape(name) + r"\b", code[start:stop])
            if len(uses) == 1:
                out.append((blanked.line(match.start(3)), name))
    return out


# a block-scope one-dimensional array with no initializer: type name[N];
_ONE_ARRAY = re.compile(r"(?<=[;{}])\s*(?:(?:volatile|register|const)\s+)*(?:(?:struct|class|union)\s+)?("
                        + _TYPE_WORDS + r")\s+([A-Za-z_]\w*)\s*\[\s*([^\]\[;={}]+?)\s*\]\s*;")


_ELEMENT_0 = re.compile(r"\s*\[\s*0\s*\]")


def fake_arrays(blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, `name[N]`) of each local array of more than one element whose every use is element 0, `buf[0]` or
    `&buf[0]`: the decompiler sized a scalar local by the stack space after it. The array is the scalar; the space
    belongs to another local (dummy_local's case) or to an inline's locals."""
    code = blanked()
    out = []
    for start, stop in _outermost((d.open, d.end) for d in blanked.defs() if d.end > d.open):
        for match in _ONE_ARRAY.finditer(code, start, stop):
            if match[1].split()[-1] in _NOT_TYPE:
                continue
            size = _integer(match[3])
            if size is not None and size <= 1:
                continue
            name = match[2]
            uses = [m.end() for m in re.finditer(r"(?<![\w.>])" + re.escape(name) + r"\b", code[match.end():stop])]
            if uses and all(_ELEMENT_0.match(code, match.end() + at) for at in uses):
                out.append((blanked.line(match.start(2)), f"{name}[{' '.join(match[3].split())}]"))
    return out


_TOKEN = re.compile(r"[A-Za-z_]\w*|0[xX][0-9A-Fa-f]+[uUlL]*|\d+(?:\.\d*)?(?:[eE][-+]?\d+)?[fFuUlL]*|->|\+\+|--"
                    r"|<<=?|>>=?|[<>=!+\-*/%&|^]=|&&|\|\||::|\S")
_STATEMENT_WORDS = {"if", "else", "for", "while", "do", "switch", "case", "return", "break", "continue", "sizeof",
                    "default", "goto"}


def _inline_pattern(code: str, definition: Definition) -> tuple[list, int] | None:
    """An inline's body as a token pattern: its parameters become ("param", i), which match any expression, and its
    locals ("local", name), which match one name; local declarations are dropped (`T x = e;` keeps `x = e;`), and a
    final `return e;` (or `r = e; return r;` for a local r) leaves `e`. None when the body has no call and only one
    statement, or fewer than three names of its own (numbers count, except in a one-statement body): a field read,
    a setter or a call forwarding a field alone is too common to say anything (musyx's `mcmdStopSample` is
    `hwBreak(svoice->id & 0xFF);`, as macHandleActive breaks its voice). The second value is the number of
    statements."""
    params = []
    for part in code[definition.params[0] + 1:definition.params[1]].split(","):
        names = re.findall(r"[A-Za-z_]\w*", re.sub(r"\[[^\]]*\]", "", part))
        if len(names) > 1:
            params.append(names[-1])
    body = code[definition.open + 1:definition.end]
    locals_ = {m[3] for m in _VAR_DECL.finditer(body) if m[1].split()[-1] not in _NOT_TYPE and m[3] not in params}
    statements, current = [], []
    for token in _TOKEN.findall(body):
        current.append(token)
        if token in (";", "{", "}"):
            statements.append(current)
            current = []
    if current:
        statements.append(current)
    kept = []
    for statement in statements:
        words = [t for t in statement if t not in ("*", "&", "const", "volatile", "struct", "class", "union")]
        if len(words) >= 3 and words[1] in locals_ and words[0] not in _STATEMENT_WORDS and \
                re.fullmatch(r"[A-Za-z_]\w*", words[0]) and words[2] in (";", "=", "["):
            if words[2] == "=":
                kept.append(statement[statement.index(words[1]):])
            continue   # `T x;` declares a local: dropped
        kept.append(statement)
    target = None   # where the returned value starts: the caller may store it, `ret = <value>`
    if kept and kept[-1][:1] == ["return"]:
        value = kept.pop()[1:-1]
        if len(value) == 1 and value[0] in locals_ and kept and kept[-1][:2] == [value[0], "="]:
            value = kept.pop()[2:-1]
        if value and not (len(value) == 1 and (value[0] in params or value[0] in locals_)):
            target = sum(map(len, kept))   # (returning a parameter or local back adds nothing to look for)
            kept.append(value)
    tokens = [t for s in kept for t in s]
    fields = {i for i in range(1, len(tokens)) if tokens[i - 1] in ("->", ".")}   # e->timeout is no parameter
    pattern = [("tok", t) if i in fields else ("param", params.index(t)) if t in params else
               ("local", t) if t in locals_ else ("tok", t) for i, t in enumerate(tokens)]
    calls = sum(1 for (kind, a), (_, b) in zip(pattern, pattern[1:]) if kind == "tok" and b == "("
                and re.fullmatch(r"[A-Za-z_]\w*", a) and a not in _STATEMENT_WORDS)
    own = {t for kind, t in pattern if kind == "tok" and re.fullmatch(r"[A-Za-z_]\w*|\d\w*", t)}
    named = {t for t in own if not t[0].isdigit()}
    if (not calls and len(kept) < 2) or len(own) < 3 or (len(kept) < 2 and len(named) < 3):
        return None
    if target is not None:
        pattern.insert(target, ("target", 0))
    return pattern, len(kept)


def _match_pattern(pattern: list, tokens: list[str], at: int) -> int | None:
    """The end of a match of an inline's pattern at tokens[at] (see _inline_pattern), or None. A parameter matches
    one balanced expression, the same text each time; a local matches one name, the same each time."""
    def match(p: int, t: int, bound: dict) -> int | None:
        if p == len(pattern):
            return t
        kind, value = pattern[p]
        if kind == "target":   # nothing, or a store of the value: `ret = `, `p->result = `
            found = match(p + 1, t, bound)
            for end in range(t, min(len(tokens), t + 12)):
                if found is not None or tokens[end] in (";", "{", "}", "(", ")", ","):
                    break
                if tokens[end] == "=":
                    found = match(p + 1, end + 1, bound)
            return found
        if kind == "tok":
            return match(p + 1, t + 1, bound) if t < len(tokens) and tokens[t] == value else None
        if (kind, value) in bound:
            seen = bound[kind, value]
            return match(p + 1, t + len(seen), bound) if tokens[t:t + len(seen)] == seen else None
        if kind == "local":
            if t < len(tokens) and re.fullmatch(r"[A-Za-z_]\w*", tokens[t]):
                return match(p + 1, t + 1, {**bound, (kind, value): [tokens[t]]})
            return None
        depth = 0
        for end in range(t, min(len(tokens), t + 40)):
            token = tokens[end]
            if token in (";", "{", "}") or (token == "," and depth == 0):
                return None
            depth += token in ("(", "[")
            depth -= token in (")", "]")
            if depth < 0:
                return None
            if depth == 0:
                found = match(p + 1, end + 1, {**bound, (kind, value): tokens[t:end + 1]})
                if found is not None:
                    return found
        return None

    return match(0, at, {})


def open_coded_inlines(rel: str, blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, inline) of each place a function writes out the body of an inline function the same source file
    defines, its parameters standing for any expressions and its locals for any names (see _inline_pattern): the
    decompiler's view of an inlined call, whose locals the other function then declares (often as dummy_locals)."""
    if Path(rel).suffix.lower() in HEADER_SUFFIXES:
        return []
    code = blanked()
    defs = [d for d in blanked.defs() if d.end > d.open]
    inlines = []
    for d in defs:
        if d.in_class:
            continue
        head_start = max(code.rfind(c, 0, d.params[0]) for c in ";{}") + 1
        if re.search(r"\b(?:__)?inline\b", code[head_start:d.params[0]]):
            found = _inline_pattern(code, d)
            if found:
                inlines.append((d, found[0]))
    if not inlines:
        return []
    out = []
    for d in defs:
        positions = [(m.start(), m[0]) for m in _TOKEN.finditer(code, d.open + 1, d.end)]
        tokens = [t for _, t in positions]
        found = []   # (start, -length, inline order, name): the longest match at a place wins
        for order, (inline, pattern) in enumerate(inlines):
            if inline is d or next((v for k, v in pattern if k == "tok"), None) not in tokens:
                continue
            at = 0
            while at < len(tokens):
                end = _match_pattern(pattern, tokens, at)
                if end is None:
                    at += 1
                    continue
                found.append((at, at - end, order, inline.name.rsplit("::", 1)[-1]))
                at = end
        covered = -1
        for at, length, _, name in sorted(found):
            if at > covered:
                out.append((blanked.line(positions[at][0]), f"{name} open-coded in {d.name.rsplit('::', 1)[-1]}"))
                covered = at - length - 1
    return out


# a cast to a pointer whose target is volatile: (volatile T *), (const volatile T *), (T *volatile *), (vu16 *)
_VOLATILE_CAST = re.compile(r"\(\s*((?:(?:const|volatile|struct|class|union)\s+)*[A-Za-z_][\w:]*(?:\s+(?:const|volatile))*"
                            r"\s*(?:\*\s*(?:(?:const|volatile)\b\s*)*)*\*\s*)\)\s*(?=[&\w(*])")
_VOLATILE_TYPEDEF = re.compile(r"\bv[us](?:8|16|32|64)\b|\bvf(?:32|64)\b")
_REGISTER_OPERAND = re.compile(r"\s*(?:\(\s*\w+\s*\)\s*)?\(?\s*(?:0[xX][0-9A-Fa-f]+|\d+)[uUlL]*\b")


def volatile_puns(rel: str, blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, cast) of each cast in game code (src/, include/) that reads or writes a plain object as volatile,
    `*(const volatile f32 *)&divisor`, `((volatile u16 *)ids)[i]`, `static_cast<volatile Body *>(p)->flags = 0`:
    a volatile only there to keep a load or a store in place. A hardware register, a cast of an integer address
    (`(volatile u16 *)0xCC002000`), is not counted; the SDK and middleware keep their own."""
    if not rel.startswith(_GAME_ROOTS):
        return []
    code = blanked()
    out = []
    for match in _VOLATILE_CAST.finditer(code):
        kind = match[1]
        pointee = kind[:kind.rfind("*")]   # what the outermost pointer points to
        if not (re.search(r"\bvolatile\b", pointee) or _VOLATILE_TYPEDEF.search(pointee)) or \
                _REGISTER_OPERAND.match(code, match.end()):
            continue
        operand = re.match(r"[&*\s]*[\w.\->]*", code[match.end():match.end() + 60])[0]
        out.append((blanked.line(match.start()), f"({' '.join(kind.split())}){operand.strip()}"))
    return out


_DIRECTIVE = re.compile(r"^[ \t]*#[ \t]*(if|ifdef|ifndef|elif|else|endif|define|undef)\b[ \t]*([A-Za-z_]\w*)?", re.M)


def repeat_defines(blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, #define NAME) of each #define of a macro the same file has already defined, with no #undef between,
    where the first is reached whenever the second is (at the same or an outer level of the same #if branches):
    `#define TPROTOCOL_CPP` before one include and again before the next. The second changes
    nothing; a macro defined in each branch of an #if/#else is not counted."""
    out = []
    path = []        # [conditional group, branch] of each open #if
    groups = 0
    defined = {}     # name -> the branch paths it was defined on
    kept = blanked.kept()
    for match in _DIRECTIVE.finditer(kept):
        word, name = match[1], match[2]
        if word in ("if", "ifdef", "ifndef"):
            groups += 1
            path.append((groups, 0))
        elif word in ("elif", "else") and path:
            path[-1] = (path[-1][0], path[-1][1] + 1)
        elif word == "endif" and path:
            path.pop()
        elif word == "undef" and name:
            defined.pop(name, None)
        elif word == "define" and name:
            here = tuple(path)
            if any(here[:len(first)] == first for first in defined.get(name, ())):
                out.append((kept.count("\n", 0, match.start()) + 1, f"#define {name}"))
            else:
                defined.setdefault(name, []).append(here)
    return out


def _integer(text: str) -> int | None:
    """The value of an integer literal (decimal, hex or octal, with any suffix), or None."""
    literal = re.fullmatch(r"\s*(0[xX][0-9A-Fa-f]+|\d+)[uUlL]*\s*", text)
    return int(literal[1], 0) if literal and not re.fullmatch(r"0\d+", literal[1]) else \
        int(literal[1], 8) if literal else None


_GOTO = re.compile(r"\bgoto\s+([A-Za-z_]\w*)\s*;")
_DECOMP_LABEL = re.compile(r"(?:block|loop|label|lbl|L|bb|jump|case|lab)_?[0-9A-Fa-f]+$")   # decomp_label's
_GAME_ROOTS = ("src/", "include/")


def gotos(rel: str, blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, goto label) of each goto in the game's own code, where it is CW's branch layout written back as jumps
    (the game is C++ written with structured flow). Middleware keeps its library's own gotos: avetcp is BSD's stack
    (tcp_input's `goto drop`, slcompress's `goto uncompressed`), and the SDKs use them for cleanup. A goto to a
    decompiler's numbered label is decomp_label's."""
    if not rel.startswith(_GAME_ROOTS):
        return []
    return [(blanked.line(m.start()), f"goto {m[1]}") for m in _GOTO.finditer(blanked())
            if not _DECOMP_LABEL.match(m[1])]


_LOOP_HEAD = re.compile(r"\b(while|for)\s*\(")
_LEAVES = re.compile(r"\b(return\b[^;{}]*|break\s*);\s*$")


def _depth_zero(body: str, at: int) -> bool:
    """Whether body[at] is outside every brace of body."""
    return body.count("{", 0, at) == body.count("}", 0, at)


def once_loops(blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, loop) of each while or for whose body always leaves: its last statement, outside every brace and not
    under an if or else, is a return or break, and nothing in it continues. The body runs at most once, so the loop
    is an if written for CW's block order (`b test; body; test:`). `while (0)` and `do { } while (0)` are no_op's."""
    code = blanked()
    out = []
    for start, stop in _outermost((d.open, d.end) for d in blanked.defs() if d.end > d.open):
        for match in _LOOP_HEAD.finditer(code, start, stop):
            close = _parenthesis(code, match.end() - 1)
            if close is None:
                continue
            brace = re.match(r"\s*\{", code[close + 1:stop])
            if not brace:
                continue   # a do-while's tail, or a body without braces
            open_ = close + brace.end()
            end = _matching(code, open_)
            body = code[open_ + 1:end]
            leave = _LEAVES.search(body)
            if not leave or not _depth_zero(body, leave.start()) or re.search(r"\bcontinue\b", body):
                continue
            prefix = body[:leave.start()].rstrip()
            if prefix and prefix[-1] not in ";{}":
                continue   # under an if, else, case or label
            out.append((blanked.line(match.start()), f"{match[1]} that never repeats"))
    return out


_OPEN_PAREN = re.compile(r"\(")
_VALUE_KEYWORD = re.compile(r"\b(?:return|if|while|switch|case|else|do|throw)\s*$")
_ATTRIBUTE_BEFORE = re.compile(r"\b(?:__attribute__|__declspec)\s*\(\s*$")


def comma_exprs(blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, expression) of each parenthesized comma expression, `(0, x)`, `f((0, x))`, `return (a, b);`: m2c's
    way of sequencing a statement it could not place into a value. A parenthesis after a name, `)`, `]` or `>` is
    a call, parameter list or template argument list (a keyword before it is not), and one holding a `;` is a for
    loop's head; attribute lists are left out."""
    code = blanked()
    if "," not in code:
        return []
    out = []
    for match in _OPEN_PAREN.finditer(code):
        at = match.start()
        before = code[max(0, at - 64):at]
        last = before.rstrip()[-1:]
        if (last and (_word(last) or last in ")]>")) and not _VALUE_KEYWORD.search(before):
            continue
        if last == "(" and _ATTRIBUTE_BEFORE.search(before):
            continue
        close = _parenthesis(code, at)
        if close is None or not _top_level(code[at + 1:close], ","):
            continue
        out.append((blanked.line(at), _normal(code[at:close + 1])[:80]))
    return out


_CNTLZW = re.compile(r"\b__cntlzw\s*\(")
_SHIFT_FIVE = re.compile(r"\s*\)?\s*>>\s*5\b")


def cntlzw_bools(blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, expression) of each `__cntlzw(x) >> 5`, `(u32)__cntlzw(x) >> 5`: m2c's spelling of `x == 0`, which
    CW compiles to cntlzw and a shift by 5 (32 leading zeros only for 0). A count of leading zeros used as a count
    (`31 - __cntlzw(width)`, a switch on it) is not counted."""
    code = blanked()
    out = []
    for match in _CNTLZW.finditer(code):
        close = _closing(code, match.end() - 1)
        if close is not None and _SHIFT_FIVE.match(code, close + 1):
            out.append((blanked.line(match.start()), _normal(code[match.start():close + 1]) + " >> 5"))
    return out


# (T *)x, (T *)&x, (T)(x), (T *)&a->b.c: a cast whose whole operand is a name, its address, or a member's address
_VAR_CAST = re.compile(r"(?<![\w)\]])\(\s*(?:(?:const|volatile)\s+)*(?:(?:struct|class|union)\s+)?(" + _TYPE_WORDS
                       + r")\s*((?:\*\s*(?:const\b\s*)?)*)\)\s*(\()?\s*(&\s*)?(this|[A-Za-z_]\w*)"
                       r"((?:\s*(?:->|\.)\s*[A-Za-z_]\w*|\s*\[[^\[\]]*\])*)\s*(?(3)\))"
                       r"(?!\s*(?:\(|\[|->|\.(?!\.)|::|\+\+|--))")
# a binary + - * / % & | ^ << >> next to an operand (not -> -- ++ && || or a unary & * after an operator), or
# the right side of its compound assignment (`slot += (u32)base`)
_ARITH_AFTER = re.compile(r"\s*(?:[+*/%^]|-(?![->])|&(?!&)|\|(?!\|)|<<|>>)(?!=)")
_ARITH_BEFORE = re.compile(r"(?:[\w)\]]\s*(?:[+*/%^]|-|&|\|)|<<|>>)=?\s*\(?\s*$")
_INDEXED = re.compile(r"\s*\)\s*\[")
_SCALAR_NAME = None   # set below from _SCALAR
_INT_NAMES = {"saddr", "uaddr", "u32", "s32", "uintptr_t", "intptr_t", "int", "long", "unsigned", "unsigned int",
              "unsigned long", "signed int", "signed long"}
_BYTE_TYPES = {"void", "u8", "s8", "char", "unsigned char", "signed char", "uint8_t", "int8_t", "byte"}


@dataclass(frozen=True)
class TypedCast:
    offset: int        # of the cast in blank(text)
    cast: str          # the type cast to, less qualifiers and its pointers: TWidget
    depth: int         # its pointer depth
    address: bool      # the operand is &name...
    name: str          # the operand's variable (this for this)
    member: bool       # the operand goes on to a member or element (&a->b)
    declared: str      # the variable's declared type ("" when unknown)
    declared_depth: int
    declared_at: int   # offset of the variable's declaration (-1 when unknown)
    text: str
    array: bool = False   # the variable is an array of declared_depth pointers
    arithmetic: bool = False   # the cast is an operand of + - * / % & | ^ << >> (or their compound assignment)
    indexed: bool = False      # ((T *)x)[i]
    returned: bool = False     # return (T)x;


_FOR_OPEN = re.compile(r"\bfor\s*\($")


def _declarations(code: str, start: int, end: int, lists: tuple = ()) -> dict[str, tuple[str, int, int, bool]]:
    """name -> (type, pointer depth, offset, array) of the variables declared between start and end: statements, and
    after a ( or , only in a parameter list (lists: their parenthesis offsets) or a for. A name declared as two types
    is dropped."""
    out: dict[str, tuple[str, int, int, bool] | None] = {}
    chunk = code[start:end]
    for match in _VAR_DECL.finditer(chunk):
        kind = " ".join(match[1].split())
        if kind in _NOT_TYPE or kind.split()[0] in _NOT_TYPE or match[3] in _NOT_TYPE:
            continue
        at = start + match.start()
        lead = code[at - 1] if at else ";"
        if lead in "(," and not any(a < at <= b for a, b in lists) \
                and not _FOR_OPEN.search(code, max(0, at - 8), at):
            continue
        array = chunk[match.end():match.end() + 1] == "["
        found = (kind, match[2].count("*"), start + match.start(3), array)
        if match[3] in out and (out[match[3]] is None or out[match[3]][:2] != found[:2]
                                or out[match[3]][3] != array):
            out[match[3]] = None
        elif match[3] not in out:
            out[match[3]] = found
    return {name: found for name, found in out.items() if found}


def _global_decls(code: str) -> dict[str, tuple[str, int, int, bool]]:
    """Variables declared at file scope (outside every body and brace), as _declarations()."""
    depth, outside, at = 0, [], 0
    for index, c in enumerate(code):
        if c == "{":
            if depth == 0:
                outside.append((at, index))
            depth += 1
        elif c == "}":
            depth = max(depth - 1, 0)
            if depth == 0:
                at = index + 1
    outside.append((at, len(code)))
    out: dict[str, tuple[str, int, int, bool] | None] = {}
    for start, end in outside:
        for name, found in _declarations(code, start, end).items():
            if name in out and (out[name] is None or out[name][:2] != found[:2] or out[name][3] != found[3]):
                out[name] = None
            elif name not in out:
                out[name] = found
    return {name: found for name, found in out.items() if found}


def typed_casts(blanked: "_Blanked", returned: bool = False) -> list[TypedCast]:
    """Each cast in a function body whose operand is a variable (or its address, or a member's address), with the
    variable's declared type: its parameter or local declaration, else the file's. Found once per file. A cast that
    is a whole return value, `return (T)x;`, only with `returned`."""
    if blanked._typed is not None:
        return blanked._typed[returned]
    code, out = blanked(), []
    defs = [d for d in blanked.defs() if d.end > d.open]
    if defs and "(" in code:
        globals_ = _global_decls(code)
        lists = tuple(d.params for d in defs if d.params[1] > d.params[0])
        for start, stop in _outermost((d.params[0], d.end) for d in defs if d.params[1] > d.params[0]):
            local = _declarations(code, start, stop, lists)
            for match in _VAR_CAST.finditer(code, start, stop):
                before = code[max(start, match.start() - 8):match.start()]
                if re.search(r"\b(?:if|while|for|switch|sizeof)\s*$", before):
                    continue
                returned = bool(re.search(r"\breturn\s*$", before))
                cast = re.sub(r"^(?:struct|class|union)\s+", "", " ".join(match[1].split()))
                if cast in _NOT_TYPE:
                    continue
                name = match[5]
                kind, depth, at, array = local.get(name) or globals_.get(name) or ("", 0, -1, False)
                arithmetic = bool(_ARITH_AFTER.match(code, match.end()) or _ARITH_BEFORE.search(code, start, match.start()))
                indexed = bool(_INDEXED.match(code, match.end())) and code[:match.start()].rstrip().endswith("(")
                out.append(TypedCast(match.start(), cast, match[2].count("*"), bool(match[4]), name,
                                     bool(match[6].strip()), kind, depth, at, _normal(match[0]), array, arithmetic,
                                     indexed, returned))
    blanked._typed = {False: [c for c in out if not c.returned], True: out}
    return blanked._typed[returned]


# integer types by (signed, bits); plain char is left out (its signedness is a compiler option)
_INT_RANGE = {"u8": (0, 8), "s8": (1, 8), "u16": (0, 16), "s16": (1, 16), "u32": (0, 32), "s32": (1, 32),
              "unsigned char": (0, 8), "signed char": (1, 8), "uint8_t": (0, 8), "int8_t": (1, 8),
              "short": (1, 16), "signed short": (1, 16), "unsigned short": (0, 16), "uint16_t": (0, 16),
              "int16_t": (1, 16), "int": (1, 32), "signed": (1, 32), "signed int": (1, 32), "long": (1, 32),
              "signed long": (1, 32), "unsigned": (0, 32), "unsigned int": (0, 32), "unsigned long": (0, 32),
              "uint32_t": (0, 32), "int32_t": (1, 32)}
_ARITH_TYPE = r"(?:(?:unsigned|signed)\s+)?(?:u8|s8|u16|s16|u32|s32|f32|f64|int|short|long|char|float|double|" \
              r"u?int(?:8|16|32)_t)|unsigned|signed"
_DOUBLE_CAST = re.compile(r"(?<![\w)\]])\(\s*(" + _ARITH_TYPE + r")\s*\)\s*\(\s*(" + _ARITH_TYPE + r")\s*\)\s*"
                          r"([A-Za-z_]\w*)\b(?!\s*(?:\(|\[|->|\.(?!\.)|::|\+\+|--))")


def _holds(inner: str, declared: str) -> bool:
    """Whether integer type inner holds every value of integer type declared."""
    if inner not in _INT_RANGE or declared not in _INT_RANGE:
        return False
    (inner_signed, inner_bits), (signed, bits) = _INT_RANGE[inner], _INT_RANGE[declared]
    return inner_bits >= bits if inner_signed == signed else inner_signed and inner_bits > bits


def int_double_casts(blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, cast) of each `(T)(U)v` where U holds every value of v's declared integer type: `(f32)(s32)adv` for
    `u8 adv`, `(u32)(s32)count` for `u16 count`. The inner cast changes nothing, so the outer one converts v as
    it is; a decompiler writes the widening it saw as a cast. v is a parameter, a local or a file-scope variable."""
    code = blanked()
    defs = [d for d in blanked.defs() if d.end > d.open and d.params[1] > d.params[0]]
    if not defs:
        return []
    globals_ = _global_decls(code)
    lists = tuple(d.params for d in defs)
    out = []
    for start, stop in _outermost((d.params[0], d.end) for d in defs):
        local = None
        for match in _DOUBLE_CAST.finditer(code, start, stop):
            if local is None:
                local = _declarations(code, start, stop, lists)
            kind, depth, _, array = local.get(match[3]) or globals_.get(match[3]) or ("", 0, -1, False)
            inner = " ".join(match[2].split())
            if kind and not depth and not array and _holds(inner, " ".join(kind.split())):
                out.append((blanked.line(match.start()), _normal(match[0])))
    return out


_PRAGMA_STACK = re.compile(r"^[ \t]*#[ \t]*pragma[ \t]+(push|pop)\b", re.M)


def pragma_balance(blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, pragma) of each `#pragma push` no `#pragma pop` later in the file restores, and each pop with no push
    before it: a file's pragmas leak into what follows it (the next file of the unit, or an includer)."""
    kept = blanked.kept()
    line = _line_index(kept)
    pushed, out = [], []
    for match in _PRAGMA_STACK.finditer(kept):
        if match[1] == "push":
            pushed.append(match.start())
        elif pushed:
            pushed.pop()
        else:
            out.append((line(match.start()), "#pragma pop without a push"))
    out += [(line(at), "#pragma push without a pop") for at in pushed]
    return sorted(out)


def redundant_casts(blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, cast) of each cast of a variable, or of its address, to the type it already has: `(T *)&t` for `T t`,
    `(T)t` for `T t`, also as a return value. A cast that changes nothing is left from a decompiler or from a
    retyping."""
    return [(blanked.line(c.offset), c.text) for c in _redundant(blanked)]


def _redundant(blanked: "_Blanked") -> list[TypedCast]:
    """The casts redundant_casts() counts."""
    code = blanked()
    return [c for c in typed_casts(blanked, returned=True)
            if c.declared and not c.member and c.name != "this" and c.cast == c.declared
            and (c.depth == c.declared_depth + c.address if not c.array else
                 not c.address and c.depth == c.declared_depth + 1)
            and not (c.depth and _pointee_qualifiers(code[_declaration_start(code, c.declared_at):c.declared_at])
                     - _pointee_qualifiers(c.text[:c.text.index(")")]))]


_QUALIFIER = re.compile(r"\b(const|volatile)\b")


def _pointee_qualifiers(text: str) -> set[str]:
    """The const and volatile of what a declaration's or a cast's pointer points to: before its last *, or all of
    it when it has none (`const T t`, whose address is a `const T *`)."""
    star = text.rfind("*")
    return set(_QUALIFIER.findall(text[:star] if star >= 0 else text))


def _declaration_start(code: str, at: int) -> int:
    """Offset where the declaration of the name at `at` begins: after the ; { } ( or , before it."""
    return max(code.rfind(mark, 0, at) for mark in ";{}(,") + 1


_CONST_VOID = re.compile(r"\bconst\s+void\s*\*\s*(?:const\s+)?$")   # a read-only buffer of any type


def void_values(blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, declaration) of each `void *` parameter or local, once, that its function casts to a pointer to some
    other type (not a byte or void pointer): the variable has that type. `const void *` stays, a read-only buffer of
    any type, and so does an operator delete's, whose parameter C++ fixes as void *."""
    seen, code, callbacks = {}, blanked(), None
    for c in typed_casts(blanked):
        if c.declared == "void" and c.declared_depth == 1 and not c.address and not c.member and c.depth \
                and c.cast not in _BYTE_TYPES and c.declared_at >= 0 and c.declared_at not in seen \
                and not _CONST_VOID.search(code, max(0, c.declared_at - 40), c.declared_at):
            if callbacks is None:
                values = _values(code)
                callbacks = [d.params for d in blanked.defs() if d.end > d.open and (
                    _passed_as_value(d.name, values) or d.name.split("::")[-1].startswith("operatordelete"))]
            if not any(start < c.declared_at < stop for start, stop in callbacks):
                seen[c.declared_at] = f"void *{c.name}"
    return [(blanked.line(at), text) for at, text in sorted(seen.items())]


_VALUE_NAME = re.compile(r"(?<![\w.>~])(?:\w+::)*([A-Za-z_]\w*)\b(?!\s*[(*&\w])")


def _values(code: str) -> set[str]:
    """Names used as values in code, other than right after a cast: `qsort(.., compare)`, `= handler;`. A
    function so used is a callback, whose signature its caller fixes; `(void *)f` in a table fixes nothing."""
    out = set()
    for match in _VALUE_NAME.finditer(code):
        at = match.start() - 1
        while at >= 0 and code[at] in " \t\n":
            at -= 1
        if at < 0 or code[at] != ")":
            out.add(match[1])
    return out


def _passed_as_value(name: str, values: set[str]) -> bool:
    """Whether the function `name` (not a constructor, destructor or operator) is used as a value (_values)."""
    parts = name.split("::")
    bare = parts[-1]
    return not (bare.startswith(("~", "operator")) or len(parts) > 1 and parts[-2] == bare) and bare in values


# Dolphin SDK calls whose address parameters are u32 in the SDK's prototypes (ar.h, ai.h)
_SDK_ADDRESS_CALL = re.compile(r"\b(?:ARQPostRequest|ARStartDMA|ARStartDMARead|ARStartDMAWrite|AIInitDMA)\s*\(")


def _sdk_arguments(code: str):
    """offset -> whether it is inside the arguments of an SDK call that takes addresses as u32."""
    return _inside(_outermost((m.end() - 1, _parenthesis(code, m.end() - 1) or m.end())
                              for m in _SDK_ADDRESS_CALL.finditer(code)))


def _pointer_ints(blanked: "_Blanked") -> list[TypedCast]:
    """The casts pointers_as_int() counts."""
    sdk = _sdk_arguments(blanked())
    return [c for c in typed_casts(blanked)
            if not c.depth and c.cast in _INT_NAMES and not c.arithmetic and not sdk(c.offset)
            and (c.address or ((c.name == "this" or c.declared_depth or c.array) and not c.member))]


def pointers_as_int(blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, cast) of each address, pointer variable or this cast to an integer: `(saddr)&pos`, `(u32)widget`,
    other than an argument of an SDK call that takes addresses as u32."""
    return [(blanked.line(c.offset), c.text) for c in _pointer_ints(blanked)]


def scalar_views(blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, cast) of each object read as an array of scalars: `((s16 *)this)[9]`, `((u32 *)widget)[i]` for a
    pointer to a class or struct."""
    return [(blanked.line(c.offset), c.text) for c in typed_casts(blanked)
            if c.indexed and c.depth == 1 and _SCALAR_NAME.match(c.cast) and not c.member and not c.address
            and (c.name == "this" or (c.declared_depth == 1 and not c.array and c.declared
                                      and not _SCALAR_NAME.match(c.declared)))]


def scalar_derefs(blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, cast) of each class or struct object read through a scalar pointer to it: `*(u16 *)entry` where entry
    is a TWidgetItem *. CodeWarrior keeps the first field at 0 and the vtable pointer after the fields; the Itanium
    ABI keeps the vtable pointer at 0."""
    code = blanked()
    return [(blanked.line(c.offset), "*" + c.text) for c in typed_casts(blanked)
            if c.depth == 1 and _SCALAR_NAME.match(c.cast) and not c.member and not c.address and not c.array
            and _DEREF_BEFORE.search(code, max(0, c.offset - 8), c.offset)
            and (c.name == "this" or (c.declared_depth == 1 and c.declared and c.declared != "void"
                                      and not _SCALAR_NAME.match(c.declared)))]


# a dereference, not a product: * after an operator, an opening bracket, a separator or a cast's own parenthesis
_DEREF_BEFORE = re.compile(r"(?:^|[=(,;{}!&|?:<>+\-]|\breturn)\s*\*\s*$")
_BYTE_CAST_HEAD = re.compile(r"\(\s*(?:const\s+)?" + _BYTE_TYPE + r"\s*\*\s*\)\s*")
_CHAIN_NAME = re.compile(r"(?:&\s*)?[A-Za-z_][\w:]*")
_CHAIN_LINK = re.compile(r"\s*(?:->|\.(?!\.))\s*[A-Za-z_]\w*")
_PLUS = re.compile(r"\s*\+(?![+=])\s*")


def _postfix_end(code: str, at: int) -> tuple[int, bool] | None:
    """(end, whether it holds a call or a cast) of the postfix expression at `at`: `(x)`, `a->b(1)[2].c`."""
    calls, end = False, at
    if code[at:at + 1] == "(":
        close = _parenthesis(code, at)
        if close is None:
            return None
        calls, end = "(" in code[at + 1:close], close + 1
    else:
        name = _CHAIN_NAME.match(code, at)
        if not name:
            return None
        end = name.end()
    while True:
        link = _CHAIN_LINK.match(code, end)
        if link:
            end = link.end()
        elif code[end:end + 1] == "(":
            close = _parenthesis(code, end)
            if close is None:
                return None
            calls, end = True, close + 1
        elif code[end:end + 1] == "[":
            close = code.find("]", end)
            if close < 0:
                return None
            end = close + 1
        else:
            return end, calls


def value_offsets(blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, text) of each byte offset added to a call's result or a cast expression, which raw_offset's pattern of
    plain names does not see: `(s8 *)get_array_entry(1) + 0x20`, `(s8 *)((u8 *)table + row) + 0`."""
    code, out = blanked(), []
    for match in _BYTE_CAST_HEAD.finditer(code):
        before = code[:match.start()].rstrip()[-1:]
        if before == ")" or before.isalnum() or before == "_":
            continue   # a parameter list's (u8 *) or a cast of a cast (cast_chain's)
        found = _postfix_end(code, match.end())
        if found is None:
            continue
        end, calls = found
        plus_at = end
        # ((s8 *)f()) + 4: the sum outside the parentheses around the cast
        if code[:match.start()].rstrip().endswith("(") and code[end:].lstrip().startswith(")"):
            plus_at = code.index(")", end) + 1
        if calls and _PLUS.match(code, plus_at):
            out.append((blanked.line(match.start()), _normal(code[match.start():end])[:80] + " + ..."))
    return out


# --- address integers, byte counts, byte views, names -----------------------------------------------------------

_ADDRESS_INT = re.compile(r"\b[su]addr\b")
# checks that count the integer cast they spell already: casts between pointers and integers, of strings and of
# functions, punned dereferences, re-typing and object macros
_ADDRESS_INT_COUNTED = ("ptr_int_roundtrip", "string_cast", "fp_cast", "punned_deref", "offset_cast",
                        "retype_macro", "alias_macro")


def _ordinals(text: str, regex: re.Pattern, line) -> dict[int, tuple[int, int]]:
    """offset -> (line, how many matches of regex precede it on that line) of each match in text."""
    out, last, n = {}, 0, 0
    for match in regex.finditer(text):
        at = line(match.start())
        n = n + 1 if at == last else 0
        last = at
        out[match.start()] = (at, n)
    return out


def address_ints(rel: str, blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, spelling) of each saddr or uaddr outside types.h, which defines them, other than in a cast another
    check counts (pointer_as_int, redundant_cast, the patterns in _ADDRESS_INT_COUNTED) or an argument of an SDK
    call that takes addresses as u32: an integer that holds an address is a pointer or a function pointer of some
    type, and one that does not is a plain count or id."""
    kept = blanked.kept()
    if rel == "include/types.h" or "addr" not in kept:
        return []
    line = _line_index(kept)
    found = _ordinals(kept, _ADDRESS_INT, line)
    if not found:
        return []
    spans = sorted(m.span() for key in _ADDRESS_INT_COUNTED for m in blanked.matches(BY_KEY[key]))
    ends = list(itertools.accumulate((b for _, b in spans), max))
    starts = [a for a, _ in spans]
    code = blanked()
    counted = set()   # (line, n-th on the line) of tokens in code that kept's tokens map to
    if _ADDRESS_INT.search(code):
        tokens = _ordinals(code, _ADDRESS_INT, blanked.line)
        offsets = sorted(tokens)
        sdk = _sdk_arguments(code)
        casts = {c.offset: code.find(")", c.offset) for c in _pointer_ints(blanked) + _redundant(blanked)}
        casts.update((c.offset, code.find(")", c.offset)) for c in typed_casts(blanked) if sdk(c.offset))
        # a callback's parameters are fixed by the caller (ARQCallback's u32)
        values = _values(code)
        casts.update(d.params for d in blanked.defs() + blanked.prototypes() if _passed_as_value(d.name, values))
        for at, close in casts.items():
            for index in range(bisect.bisect_left(offsets, at), bisect.bisect_left(offsets, close)):
                counted.add(tokens[offsets[index]])
    out = []
    for at, place in found.items():
        index = bisect.bisect_right(starts, at) - 1   # spans starting at or before the token
        if index >= 0 and ends[index] > at or place in counted:
            continue
        cast = _ADDRESS_CAST.match(kept, _skip_back(kept, at))
        if cast:
            end = _operand_end(kept, cast.end())
            if _ADDRESS_MATH_AFTER.match(kept, end) or _ADDRESS_MATH_BEFORE.search(kept, 0, cast.start()):
                continue   # an address in arithmetic, or narrowed to its halves: what the integer type is for
            out.append((place[0], _normal(kept[cast.start():end])))
            continue
        stop = re.compile(r"[;{}=,\n]").search(kept, at)
        out.append((place[0], _normal(kept[at:stop.start() if stop else len(kept)])))
    return out


# (saddr) or (uaddr *): a cast to an address integer or a pointer to one
_ADDRESS_CAST = re.compile(r"\(\s*(?:const\s+)?[su]addr\s*\**\s*\)\s*")
_INTEGER_CAST = r"\(\s*(?:unsigned\s+|signed\s+)?(?:[us](?:8|16|32)|char|short|int|long|[su]addr)\s*\)"
# a binary + - * / % & | ^ << >> after an operand, or its compound assignment
_ADDRESS_MATH_AFTER = re.compile(r"\s*(?:[+*/%^]|-(?![->])|&(?!&)|\|(?!\|)|<<|>>)(?![+])")
_ADDRESS_MATH_BEFORE = re.compile(r"(?:(?:[\w)\]]\s*(?:[+*/%^]|-|&|\|)|<<|>>)=?|" + _INTEGER_CAST + r")\s*\(?\s*$")


def _skip_back(text: str, at: int) -> int:
    """The offset of the ( before the type at `at` (spaces between), or `at` when there is none."""
    index = at - 1
    while index >= 0 and text[index] in " \t":
        index -= 1
    return index if index >= 0 and text[index] == "(" else at


def _operand_end(text: str, at: int) -> int:
    """The end of the operand a cast at `at` applies to: casts, unary operators, a name or a parenthesized
    expression, and what follows it (calls, subscripts, members)."""
    while True:
        prefix = re.compile(r"\s*(?:[&*!~-](?![=&])|" + r"\(\s*(?:const\s+)?(?:(?:struct|class|union)\s+)?"
                            r"[A-Za-z_][\w:]*\s*\**\s*\))").match(text, at)
        if not prefix or prefix.end() == at:
            break
        at = prefix.end()
    word = re.compile(r"\s*[A-Za-z_]\w*|\s*\d\w*").match(text, at)
    if word:
        at = word.end()
    elif re.compile(r"\s*\(").match(text, at):
        at = (_parenthesis(text, text.index("(", at)) or at) + 1
    while True:
        more = re.compile(r"\s*(?:->|\.(?!\.)|::)\s*~?[A-Za-z_]\w*|\s*[(\[]").match(text, at)
        if not more:
            return at
        if more[0].endswith("("):
            at = (_parenthesis(text, more.end() - 1) or more.end() - 1) + 1
        elif more[0].endswith("["):
            close = _matching_bracket(text, more.end() - 1)
            at = close + 1 if close else more.end()
        else:
            at = more.end()


def _matching_bracket(text: str, at: int) -> int | None:
    depth = 0
    for index in range(at, min(len(text), at + 400)):
        depth += text[index] == "["
        depth -= text[index] == "]"
        if not depth:
            return index
    return None


# memory and cache calls by their byte count (the last argument), the allocators by their only argument
_BYTE_COUNT_CALL = re.compile(r"(?<![\w.>:])(memcpy|memset|memmove|bzero|strncpy|DCFlushRange|DCInvalidateRange|"
                              r"DCStoreRange|fill_memory|move_data|alloc|alloc_from_heap|sys_alloc|xmalloc|malloc)"
                              r"\s*\(")
_ALLOCATORS = {"alloc", "alloc_from_heap", "sys_alloc", "xmalloc", "malloc"}
_LITERAL_COUNT = re.compile(r"\s*(?:\(\s*(?:u32|s32|int|size_t|unsigned(?:\s+int)?)\s*\)\s*)?"
                            r"(0x[0-9A-Fa-f]+|\d+)[uUlL]*\s*")


def byte_counts(blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, call) of each memory copy, fill or cache call, or allocation, given its byte count as a number other
    than 0 or 1: the size of what it copies or allocates is sizeof or offsetof of a type, or a named constant."""
    code = blanked()
    out = []
    for match in _BYTE_COUNT_CALL.finditer(code):
        close = _parenthesis(code, match.end() - 1)
        if close is None:
            continue
        args = code[match.end():close]
        commas = _top_level(args, ",")
        if bool(commas) == (match[1] in _ALLOCATORS):
            continue
        count = _LITERAL_COUNT.fullmatch(args[commas[-1] + 1:] if commas else args)
        if count and int(count[1], 0) > 1:
            out.append((blanked.line(match.start()), _normal(f"{match[1]}({args})")))
    return out


def byte_views(blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, cast) of each value read a byte at a time through its address, `((u8 *)&x)[i]`, other than a byte
    variable or array's own. `*((u8 *)&x + n)` is punned_deref's and raw_offset's."""
    return [(blanked.line(c.offset), c.text) for c in typed_casts(blanked)
            if c.indexed and c.depth == 1 and c.address and c.cast in _BYTE_TYPES - {"void"}
            and not (not c.member and c.declared in _BYTE_TYPES and not c.declared_depth)]


# an lvalue chain: name, this, members, subscripts
_LVALUE = r"(?:this|[A-Za-z_]\w*)(?:\s*(?:->|\.(?!\.)|::)\s*[A-Za-z_]\w*|\s*\[[^\[\]]*\])*"
_LVALUE_END = r"(?!\s*(?:->|\.(?!\.)|::|\[|\w))"
# (u8 *)&x and (u8 *)(&x): the address of an object as bytes
_BYTE_ADDRESS = re.compile(r"\(\s*(?:const\s+)?(" + _BYTE_TYPE + r")\s*\*\s*\)\s*(\(\s*)?&\s*(" + _LVALUE + r")"
                           + _LVALUE_END + r"\s*(?(2)\))")
# a function-like macro whose body indexes its parameter: it reads the argument a byte at a time
# (musyx's `#define READ_LE32(bytes) ((bytes)[0] | (bytes)[1] << 8 | ...)`)
_INDEXING_MACRO = re.compile(r"(?m)^[ \t]*#[ \t]*define[ \t]+(\w+)\(\s*(\w+)\s*\)[^\n]*\(\s*\2\s*\)\s*\[")
# callees handed a field's address as the start of a byte stream that runs past the field:
# NetDhcp's dhcp_request_step, 0x80424088 `addi r3,r31,1736; bl parse_dhcp_lease_times`, starts the option walk
# at the reply's magic cookie (the options follow it in the packet)
_BYTE_STREAM_CALLEES = {"parse_dhcp_lease_times"}


def _callee(code: str, at: int) -> str | None:
    """The function whose argument list the offset `at` is in, at its top level: None in a statement, a
    subscript, a braced list or a parenthesized expression."""
    depth, index = 0, at - 1
    while index >= 0:
        c = code[index]
        if c in ")]}":
            depth += 1
        elif c in "([{":
            if depth == 0:
                break
            depth -= 1
        elif c == ";" and depth == 0:
            return None
        index -= 1
    if index < 0 or code[index] != "(":
        return None
    name = re.search(r"([A-Za-z_]\w*)\s*$", code[max(0, index - 80):index])
    return name[1] if name and name[1] not in _NOT_CALL else None


def byte_args(blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, call) of each object handed to a function as bytes, `f((u8 *)&e)`: a whole argument that casts an
    object's address to a byte pointer. The callee takes bytes where it works on the object. Not counted: a
    macro of the file that indexes its argument (it reads a value a byte at a time, `READ_LE32((u8 *)&x)`), a
    `(char *)` cast of an array element (text in a byte buffer, only the signedness changes:
    `NetCopyString((char *)&hash_input[1], secret)`), and the callees in _BYTE_STREAM_CALLEES."""
    code = blanked()
    out = []
    macros = {m[1] for m in _INDEXING_MACRO.finditer(blanked.kept())} if "define" in blanked.text else set()
    for match in _BYTE_ADDRESS.finditer(code):
        start, end = match.start(), match.end()
        while True:   # through parentheses around the argument, `f(0, ((u8 *)&pos))`
            open_at = len(code[:start].rstrip()) - 1
            close = re.compile(r"\s*\)").match(code, end)
            if (open_at < 1 or code[open_at] != "(" or not close
                    or code[:open_at].rstrip()[-1:] not in ("(", ",")):
                break
            start, end = open_at, close.end()
        before = code[:start].rstrip()[-1:]
        after = re.compile(r"\s*([,)])").match(code, end)
        if before not in ("(", ",") or not after:
            continue
        callee = _callee(code, start)
        if callee is None or callee in macros or callee in _BYTE_STREAM_CALLEES:
            continue
        if re.fullmatch(r"char", match[1]) and match[3].rstrip().endswith("]"):
            continue
        out.append((blanked.line(match.start()), f"{callee}: {_normal(match[0])}"))
    return out


# (T *)(u8 *)x, (T *)((void *)&x): a pointer cast applied directly to a byte or void pointer cast of a value
_CAST_CHAIN = re.compile(r"(?<![\w)\]])\(\s*(?:const\s+)?(?:(?:struct|class|union)\s+)?[A-Za-z_][\w:]*\s*\*+\s*\)"
                         r"\s*(\(\s*)?\(\s*(?:const\s+)?(?:" + _BYTE_TYPE + r"|void)\s*\*\s*\)\s*(\(\s*)?&?\s*"
                         + _LVALUE + _LVALUE_END + r"\s*(?(2)\))\s*(?(1)\))")


def cast_chains(blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, cast) of each pointer cast applied directly to a byte or void pointer cast, `(T *)(u8 *)&x`,
    `(T *)((void *)p)`: the inner cast changes nothing the outer one does not. Byte arithmetic between the casts,
    `(T *)((u8 *)p + 0x10)`, is raw_offset's and offset_cast's."""
    code = blanked()
    return [(blanked.line(m.start()), _normal(m[0])) for m in _CAST_CHAIN.finditer(code)]


# 0U, 0u, 0UL: an unsigned zero
_ZERO_U = re.compile(r"(?<![\w.])0(?:[uU][lL]{0,2}|[lL]{1,2}[uU])(?![\w.])")
_ZERO_U_LEAD = re.compile(r"(?:[!=<>]=|[<>]|(?<![!=<>+\-*/%&|^])=|\breturn|\bcase|[(,])\s*$")


def zero_us(blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, use) of each unsigned zero, `0U`, that is a whole value: assigned, returned, passed, a case label or
    one side of a compare. As an operand of arithmetic or of a ?: it can set the expression's type, and is not
    counted."""
    code, out = blanked(), []
    for m in _ZERO_U.finditer(code):
        before = code[max(0, m.start() - 24):m.start()]
        lead = _ZERO_U_LEAD.search(before)
        if not lead or _ARITH_AFTER.match(code, m.end()) or re.match(r"\s*[?:](?!:)", code[m.end():]) \
                and not lead[0].lstrip().startswith("case"):
            continue
        out.append((blanked.line(m.start()), _normal(lead[0] + " " + m[0])))
    return out


# a cast of a name to a pointer to a type: (TItemData *)item, (const Vec *)p
_NAME_PTR_CAST = re.compile(r"\(\s*(?:const\s+)?(?:(?:struct|class|union)\s+)?([A-Za-z_]\w*)\s*\*\s*\)\s*(\(\s*)?"
                            r"([A-Za-z_]\w*)\b(?!\s*(?:\[|->|\.(?!\.)|\(|::))")
_NOT_RECORD = _BYTE_TYPES | set(_INT_RANGE) | {"f32", "f64", "float", "double", "long", "short", "int", "unsigned",
                                               "signed", "bool", "BOOL", "uaddr", "saddr"}


def byte_param_views(blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, function: cast) of each byte pointer parameter, `u8 *item`, its function's body casts whole to a pointer
    to a record type: `(TItemData *)item`, `reinterpret_cast<TItemData *>(item)`. The parameter is that record. A
    parameter the body also walks or indexes as bytes (`item[4]`, `item + 8`, `item++`) is a buffer and is not
    counted, nor is a function the file takes as a value, `register_protocol_handler(0x806, arp_handle_packet)`: the
    callback type it is stored as fixes its parameters. The first cast in a function is the one shown."""
    code, out = blanked(), []
    for d in blanked.defs():
        if d.end <= d.open or d.params[1] <= d.params[0] + 1:
            continue
        owner, _, bare = d.name.rpartition("::")
        if bare != owner.rpartition("::")[2] and re.search(r"[(,=&]\s*" + re.escape(bare) + r"\s*[,);]", code):
            continue   # stored as a callback: its type fixes the parameters
        params = _declarations(code, d.params[0], d.params[1] + 1, (d.params,))
        bytes_ = {name for name, (kind, depth, _, array) in params.items()
                  if depth == 1 and not array and re.sub(r"\bconst\s*", "", kind).strip() in _BYTE_TYPES - {"void"}}
        if not bytes_:
            continue
        body = code[d.open:d.end]
        seen = set()
        for m in _NAME_PTR_CAST.finditer(body):
            name = m[3]
            if name not in bytes_ or name in seen or m[1] in _NOT_RECORD:
                continue
            if m[2] and not re.match(r"\s*\)", body[m.end():]):
                continue   # (T *)(item + 4): arithmetic inside the parentheses
            if re.search(r"(?<![\w.>])" + name + r"\s*(?:\[|[-+](?!>)|\+\+|--)|(?:\+\+|--|[-+]\s*)" + name + r"\b"
                         r"|\*\s*" + name + r"\b(?!\s*\))", body):
                seen.add(name)
                continue   # walked or indexed as bytes: a buffer
            seen.add(name)
            out.append((blanked.line(d.open + m.start()), f"{d.name}: ({m[1]} *){name}"))
    return out


# x = (T)(x op y);: the assignment of a cast of the variable combined with something
_SELF_CAST_ASSIGN = re.compile(r"(?<=[;{}])\s*(" + _LVALUE + r")\s*=\s*\(\s*(" + _ARITH_TYPE + r")\s*\)\s*\(\s*("
                               + _LVALUE + r")\s*(<<|>>|[-+*/%&|^])(?![=&|])")
_INT32 = {"s32", "u32", "int", "unsigned", "unsigned int", "signed", "signed int", "long", "unsigned long",
          "signed long", "int32_t", "uint32_t"}
# binding strength of the binary operators: a tighter operator in the rest keeps `x op= rest` the same value
_BINDING = {"*": 10, "/": 10, "%": 10, "+": 9, "-": 9, "<<": 8, ">>": 8, "<": 7, ">": 7, "<=": 7, ">=": 7,
            "==": 6, "!=": 6, "&": 5, "^": 4, "|": 3, "&&": 2, "||": 1, "?": 0}
_BINARY = re.compile(r"(?<=[\w)\]])\s*(<<|>>|<=|>=|==|!=|&&|\|\||[-+*/%&|^<>?])(?![=&|>])")


def self_cast_assigns(blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, statement) of each `x = (T)(x op rest);` where the cast is a 32-bit integer type (a value of 32 bits
    or fewer comes back unchanged), every operator at the top of `rest` binds tighter than `op`, and `x` is an
    integer: `op` is a bit operator or a shift, or `x` is declared in the file as an integer of 32 bits or fewer.
    A cast to a narrower type is a real truncation, and a 16-bit one is left out (CW lays out
    `rotation.y = (u16)(rotation.y + 0x400)` differently from `+=`)."""
    code, out = blanked(), []
    known = None
    for m in _SELF_CAST_ASSIGN.finditer(code):
        if _normal(m[1]) != _normal(m[3]) or " ".join(m[2].split()) not in _INT32:
            continue
        close = _parenthesis(code, code.index("(", code.index(")", m.end(2)) + 1))
        if close is None or not re.match(r"\s*;", code[close + 1:]):
            continue
        rest = code[m.end():close]
        level = 0
        tops = []
        index = 0
        while index < len(rest):
            c = rest[index]
            if c in "([":
                level += 1
            elif c in ")]":
                level -= 1
            elif level == 0:
                op = _BINARY.match(rest, index)
                if op:
                    tops.append(op[1])
                    index = op.end()
                    continue
            index += 1
        if level or any(_BINDING[t] <= _BINDING[m[4]] for t in tops):
            continue
        if m[4] not in ("<<", ">>", "&", "|", "^"):
            if known is None:
                known = {}
                for d in blanked.defs():
                    if d.end > d.open and d.params[1] > d.params[0]:
                        for name, found in _declarations(code, d.params[0], d.end, (d.params,)).items():
                            known.setdefault((d.params[0], d.end), {})[name] = found
                known["*"] = _global_decls(code)
            scope = next((v for k, v in known.items() if k != "*" and k[0] <= m.start() < k[1]), {})
            name = m[1].strip()
            found = scope.get(name) or known["*"].get(name)
            kind = found and " ".join(found[0].split())
            if not found or found[1] or found[3] or kind not in _INT_RANGE:
                continue
        out.append((blanked.line(m.start(1)), f"{_normal(m[1])} = ({_normal(m[2])})({_normal(m[3])} {m[4]} ...)"))
    return out


# (T)(x), (T *)(p->q), (T)(3): a cast whose operand is a parenthesized name, member chain or number
_PAREN_CAST = re.compile(r"(?<![\w)\]])\(\s*(?:const\s+)?(?:" + _ARITH_TYPE + r"|bool|(?:(?:struct|class|union)\s+)?"
                         r"[A-Za-z_][\w:]*\s*\*+)\s*\)\s*\(\s*(?:-\s*)?(?:&\s*)?(?:" + _LVALUE + _LVALUE_END
                         + r"|(?:0[xX][0-9A-Fa-f]+|\d+(?:\.\d*)?(?:[eE][-+]?\d+)?)[fFuUlL]*)\s*\)(?!\s*[\w(~!])")


def paren_casts(blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, cast) of each cast whose operand is a parenthesized name, member chain, address or number: `(T)(x)`,
    `(int)(voice->token)`, `(u32)(0xFF000000)`. The parentheses group nothing. An all-caps name is left out (a
    macro's body may need them), and so is a second cast, `(f32)(s32)x` and `(s32)(uaddr)&x`, whose parenthesized
    operand is a type."""
    code = blanked()
    return [(blanked.line(m.start()), _normal(m[0])) for m in _PAREN_CAST.finditer(code)
            if not re.search(r"\(\s*-?\s*(?:[A-Z][A-Z0-9_]+|" + _SCALAR + r")\s*\)$", m[0])]


# a multiplication by zero: `[i * 0]`, `0 * x`
_ZERO_TIMES = re.compile(r"(?<![\w.])0[uUlL]*\s*\*(?!=)\s*(?=[\w(])|(?<=[\w)\]])\s*\*\s*0[uUlL]*(?![\w.])")


def zero_multiplies(blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, expression) of each multiplication by zero, `&p[(page == other) * 0]`: a value that is always 0,
    kept to make the compiler evaluate the other operand."""
    code, out = blanked(), []
    for m in _ZERO_TIMES.finditer(code):
        line_start = code.rfind("\n", 0, m.start()) + 1
        line_end = code.find("\n", m.end())
        out.append((blanked.line(m.start()), _normal(code[line_start:line_end if line_end >= 0 else None])[:80]))
    return out


# this compared with a null pointer: `this == NULL`, `NULL != this`, `!this`, `(u8 *)this != NULL`
_THIS_NULL = re.compile(r"\bthis\s*[!=]=\s*(?:NULL|nullptr|0)\b|\b(?:NULL|nullptr|0)\s*[!=]=\s*(?:\([^()]*\)\s*)?"
                        r"this\b|!\s*this\b(?!\s*(?:->|\.|\[))")


def this_nulls(blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, test) of each test of `this` against a null pointer in a member: `this` is never null in C++, so the
    test is a null-checked call of the member (the caller's `obj != NULL && obj->f()`) written out in it."""
    code = blanked()
    return [(blanked.line(m.start()), _normal(m[0])) for m in _THIS_NULL.finditer(code)]


# the declarator of a member definition, up to its parameter list: Class::name, Class::~Class, Class::operator=
_MEMBER_HEAD = re.compile(r"((?:[A-Za-z_]\w*\s*::\s*)+(?:~?[A-Za-z_]\w*|operator\s*[^\s\w(][^\s(]*|operator\s*\(\s*\)))\s*$")


def extern_c_member_defs(text: str, blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, first member) of each `extern "C" {` block in a C++ source file that defines class members: a
    member keeps C++ linkage wherever it is defined, so the block does nothing for it. One finding per block."""
    code, out = blanked(), []
    for match in _EXTERN_C.finditer(text):
        at = match.end()
        if code[match.start():match.start() + 6] != "extern" or code[at:at + 1] != "{":
            continue
        stop, begin, index = _matching(code, at), at + 1, at + 1
        while index < stop:
            c = code[index]
            if c == ";" or c == "}":
                begin = index + 1
            elif c == "{":
                head = code[begin:index]
                params = head.find("(", head.find("operator") + 9 if "operator" in head else 0)
                member = params > 0 and _MEMBER_HEAD.search(head[:params])
                if member:
                    out.append((blanked.line(match.start()), f'extern "C" {{ {_normal(member[1])}'))
                    break
                index = begin = _matching(code, index) + 1
                continue
            index += 1
    return out


# a name ending in a number: decimal digits, or after a _ a hex number that starts with a digit or is upper case
# (`bit2000`, `flag_3cc`, `step_4430`; `pict05a` and `float2dec` end in words)
_NUMBER_TAIL = re.compile(r"(?<=[a-z])\d{3,}$|_(?:\d{3,}|(?=[0-9A-F]*\d)(?:\d[0-9a-f]{2,}|[0-9A-F]{3,}))$")
# numbers that are the thing named: a pixel format (`argb_to_rgb555`), a quest opcode whose community name is its
# number (`qst_op_nop_F821`, after newserv's nop_F821)
_NAMED_NUMBER = re.compile(r"(?i:a?rgba?|bgra?)\d+$|^qst_op_\w*_F[89A-F][0-9A-F]{2}$")
# names other checks count: address and offset names, decompiler names, padding
_NUMBERED_ELSEWHERE = ("data_label", "function_placeholder", "address_in_name", "offset_member", "hex_name",
                       "hash_type", "decomp_temp", "stack_local", "arg_name", "ghidra_temp", "slot_name",
                       "blob_type")
_PAD_NAME = re.compile(r"(?:m_)?pad_?[0-9A-Fa-f]+$")


def number_names(blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, name) of each function, member function or file-scope variable declared or defined with a name
    ending in a number (`set_flag_400`, `run_step_4430`) that no other name check counts: the number is a flag,
    an offset or a step the name should say in words."""
    code = blanked()
    if not re.search(r"\d{3}|[0-9A-Fa-f]{3}\b", code):
        return []
    found = {}
    for d in [*blanked.defs(), *blanked.prototypes()]:
        found.setdefault(d.params[0], d.name.rsplit("::", 1)[-1])
    for name, (_, _, at, _) in _global_decls(code).items():
        found.setdefault(at, name)
    out = []
    for at, name in sorted(found.items()):
        if _NUMBER_TAIL.search(name) and not _PAD_NAME.match(name) and not _ADDRESS_IDENT.search(name) \
                and not _NAMED_NUMBER.search(name) \
                and not any(BY_KEY[key].regex.search(name) for key in _NUMBERED_ELSEWHERE):
            out.append((blanked.line(at), name))
    return out


_LABEL_USE = re.compile(r"\bgoto\s+$")
_LABEL_DEF = re.compile(r"\s*:(?!:)")
_LABEL_START = re.compile(r"(?:^|[;{}])\s*$")
_VAGUE_WORDS = {"unknown", "unk", "stuff", "thing", "something", "smth", "whatever", "mystery", "placeholder"}
_VAGUE_HINT = re.compile(r"(?i)unk|stuff|thing|smth|whatever|mystery|placeholder")
_WORD = re.compile(r"[A-Z]+(?=[A-Z][a-z]|\d|$)|[A-Z]?[a-z]+|\d+")
# The SDK's own names, spelled as its headers spell them: not the game's to rename.
_SDK_VAGUE = {"GBA_JOYBOOT_UNKNOWN_STATE"}   # libs/dolphin/include/dolphin/gba.h


def vague_names(blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, identifier) of each identifier holding a word that says nothing (unknown, unk, stuff, thing,
    something, smth, whatever, mystery, placeholder), its words split at _ and case changes. Names offset_member and
    address_type count (`unk_30`, `TUnk_804C88A8`) and names holding an address are theirs; a goto label names a case
    of the code (`goto unknown;` for an unrecognized format), not a thing nobody has read; an SDK name (_SDK_VAGUE) is
    the SDK's spelling."""
    kept = blanked.kept()
    if not _VAGUE_HINT.search(kept):
        return []
    spans = sorted(m.span() for key in ("offset_member", "address_type") for m in blanked.matches(BY_KEY[key]))
    ends = list(itertools.accumulate((b for _, b in spans), max))
    starts = [a for a, _ in spans]
    line = _line_index(kept)
    out = []
    for match in _IDENTIFIER.finditer(kept):
        name = match[0]
        if name in _SDK_VAGUE or not _VAGUE_HINT.search(name) or not any(w.lower() in _VAGUE_WORDS for part in name.split("_")
                                                   for w in _WORD.findall(part)):
            continue
        index = bisect.bisect_left(starts, match.end()) - 1   # spans starting before the name ends
        if index >= 0 and ends[index] > match.start() or _ADDRESS_IDENT.search(name) \
                or _LABEL_USE.search(kept, 0, match.start()) or _LABEL_DEF.match(kept, match.end()) \
                and _LABEL_START.search(kept, 0, match.start()):
            continue
        out.append((line(match.start()), name))
    return out


_VOID_CAST = re.compile(r"\(\s*(?:const\s+)?void\s*\*\s*\)\s*(?!\s|0\b|NULL\b|\)|,)")
_NOT_CALL = {"if", "while", "switch", "return", "sizeof", "for", "do", "else", "case"}


def void_args(blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, argument) of each `(void *)` cast on a call's argument, other than of 0 or NULL: a pointer converts to
    void * by itself, so the cast either does nothing or turns an integer into a pointer."""
    code, out = blanked(), []
    for match in _VOID_CAST.finditer(code):
        depth, at = 0, match.start() - 1
        while at >= 0:
            c = code[at]
            if c in ")]}":
                depth += 1
            elif c in "([{":
                if depth == 0:
                    break
                depth -= 1
            elif c == ";" and depth == 0:
                at = -1
                break
            at -= 1
        if at < 0 or code[at] != "(":
            continue
        callee = re.search(r"([A-Za-z_]\w*)\s*$", code[max(0, at - 80):at])
        if not callee or callee[1] in _NOT_CALL or _drops_const(blanked, match.start()):
            continue
        end, depth = match.end(), 0
        while end < len(code):
            c = code[end]
            if c in "([{":
                depth += 1
            elif c in ")]}":
                if depth == 0:
                    break
                depth -= 1
            elif c == "," and depth == 0 or c == ";":
                break
            end += 1
        out.append((blanked.line(match.start()), _normal(code[match.start():end])))
    return out


def _drops_const(blanked: "_Blanked", at: int) -> bool:
    """The `(void *)` cast at `at` only takes the const off a `const void *`: it is spelled const_cast (which changes
    nothing else), or it casts a variable declared `const void *`."""
    if blanked.text.startswith("const_cast", at) or blanked.text.startswith("const_cast", at - 1):
        return True
    code = blanked()
    return any(c.offset == at and c.declared == "void" and c.declared_depth == 1 and c.depth == 1
               and not c.address and not c.member and "const" not in _pointee_qualifiers(c.text[:c.text.index(")")])
               and "const" in _pointee_qualifiers(code[_declaration_start(code, c.declared_at):c.declared_at])
               for c in typed_casts(blanked))


_MACRO = re.compile(r"(?m)^[ \t]*#[ \t]*define[ \t]+(\w+)\(([^)\n]*)\)((?:[^\n]*\\\n)*[^\n]*)")


_RVALUE_ADDR = re.compile(
    r"&\s*(?:static_cast\s*<\s*const\s+[^>]+\&\s*>\s*\(|\(\s*const\s+[^)]+\&\s*\))"
    r"|(?<=[\(,=?:])\s*&\s*[A-Za-z_]\w*\s*\([^()]*\)(?!\s*(?:->|\.|\[))"
)


def rvalue_addrs(blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, text) of each address taken of a cast-to-const-reference or direct function-call temporary outside
    `#ifdef __MWERKS__`: CodeWarrior accepts them with a warning, while standard C++ compilers reject them."""
    code, conds, out = blanked(), _conditions(blanked.kept()), []
    for match in _RVALUE_ADDR.finditer(code):
        where = blanked.line(match.start())
        if ("__MWERKS__", True) not in conds[where - 1]:
            out.append((where, _normal(match[0])))
    return out


_UNION_HEAD = re.compile(r"\bunion\b(?:\s+[A-Za-z_]\w*)?\s*\{")
_WORD_MEMBER = re.compile(r"\b(?:u32|s32|uint32_t|int32_t)\s+[A-Za-z_]\w*\s*;")
_BYTE_STRUCT = re.compile(r"\bstruct\b(?:\s+[A-Za-z_]\w*)?\s*\{")
_BYTE_FIELD = re.compile(r"^(?:u8|s8|unsigned\s+char|signed\s+char|uint8_t|int8_t)\s+"
                         r"([A-Za-z_]\w*(?:\s*,\s*[A-Za-z_]\w*)*)$")


def endian_unions(blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, text) of each union overlaying a 32-bit integer with a 4-byte struct whose fields are not ordered by
    `PSO_LITTLE_ENDIAN`: the named bytes read the wrong lanes on a little-endian CPU."""
    code, kept, out = blanked(), blanked.kept(), []
    for match in _UNION_HEAD.finditer(code):
        brace = match.end() - 1
        close = _matching(code, brace)
        if close <= brace:
            continue
        union_body = code[brace + 1:close]
        if not _WORD_MEMBER.search(union_body):
            continue
        for sm in _BYTE_STRUCT.finditer(code, brace + 1, close):
            sbrace = sm.end() - 1
            sclose = _matching(code, sbrace)
            if sclose <= sbrace or sclose >= close:
                continue
            if "PSO_LITTLE_ENDIAN" in kept[sbrace + 1:sclose]:
                continue
            stmts = [s.strip() for s in code[sbrace + 1:sclose].split(";") if s.strip()]
            names, all_bytes = [], True
            for st in stmts:
                fm = _BYTE_FIELD.match(st)
                if not fm:
                    all_bytes = False
                    break
                names += [n.strip() for n in fm[1].split(",")]
            if all_bytes and len(names) == 4:
                out.append((blanked.line(match.start()), _normal(match[0].rstrip("{"))))
                break
    return out


def cast_macros(blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, `#define NAME`) of each function-like macro whose body casts one of its parameters to a pointer to some
    type other than void or a byte: each use re-types an argument out of sight."""
    kept, out = blanked.kept(), []
    if "define" not in kept:
        return out
    line = _line_index(kept)
    for match in _MACRO.finditer(kept):
        for param in (p.strip() for p in match[2].split(",")):
            if param and param != "..." and re.search(
                    r"\(\s*(?:const\s+)?(?:(?:struct|class|union)\s+)?(?!(?:void|" + _BYTE_TYPE + r")\s*\*)[A-Za-z_][\w:]*\s*\*+\s*(?:const\s*)?\)"
                    r"\s*\(?\s*" + re.escape(param) + r"\b", match[3]):
                out.append((line(match.start()), f"#define {match[1]}"))
                break
    return out


_VIRTUAL_MEMBER = re.compile(r"\bvirtual\b[^;{}()]*?(~?[A-Za-z_]\w*)\s*\(")


def virtual_members(blanked: "_Blanked") -> list[tuple[str, str]]:
    """(class, member) of each member declared `virtual` in a class body here (a nested class's count as its outer
    class's)."""
    code, out = blanked(), []
    for offset, _, name in blanked.bodies():
        brace = code.find("{", offset)
        close = _matching(code, brace) if brace >= 0 else -1
        if close > brace:
            out += [(name, match[1]) for match in _VIRTUAL_MEMBER.finditer(code, brace, close)]
    return out


_THIS_FIRST = re.compile(r"\s*(?:\(\s*[\w:]+\s*\*\s*\)\s*)?this\s*[,)]")


def self_qualified_calls(blanked: "_Blanked") -> list[tuple[str, str, str, int]]:
    """(class, member, call, line) of each `C::m(...)` in the body of a member of C, m not C's constructor or
    destructor and the first argument not this (static_this counts those). A name the body or the parameter list
    also uses as a variable is left out: there the qualifier picks the member over the local."""
    code, out = blanked(), []
    for d in blanked.defs():
        owner = d.owner
        if not owner or d.end <= d.open or owner + "::" not in code[d.open:d.end]:
            continue
        body = code[d.open:d.end]
        for match in re.finditer(r"(?<![\w:>.])" + re.escape(owner) + r"::(~?\w+)\s*\(", body):
            name = match[1]
            if name in (owner, "~" + owner) or _THIS_FIRST.match(body, match.end()):
                continue
            uses = code[d.params[0]:d.params[1] + 1] + body
            if re.search(r"(?<![\w:>.~])" + re.escape(name) + r"\b(?!\s*\()", uses):
                continue
            out.append((owner, name, f"{owner}::{name}(...)", blanked.line(d.open + match.start())))
    return out


def base_qualified_calls(blanked: "_Blanked") -> list[tuple[str, str, str, str, int]]:
    """(class, qualifier, member, call, line) of each `X::m(...)` in the body of a member of a class other than X,
    m not X's constructor or destructor and the first argument not this. relations() keeps those where X is a base
    of the class and nothing between them hides m. A name the body or the parameter list also uses as a variable is
    left out, as in self_qualified_calls()."""
    code, out = blanked(), []
    for d in blanked.defs():
        owner = d.owner
        if not owner or d.end <= d.open or "::" not in code[d.open:d.end]:
            continue
        body = code[d.open:d.end]
        for match in re.finditer(r"(?<![\w:>.~])([A-Za-z_]\w*)::(~?\w+)\s*\(", body):
            qualifier, name = match[1], match[2]
            if qualifier == owner or name.lstrip("~") == qualifier or _THIS_FIRST.match(body, match.end()):
                continue
            uses = code[d.params[0]:d.params[1] + 1] + body
            if re.search(r"(?<![\w:>.~])" + re.escape(name) + r"\b(?!\s*\()", uses):
                continue
            out.append((owner, qualifier, name, f"{qualifier}::{name}(...)", blanked.line(d.open + match.start())))
    return out


_DECLARED_NAME = re.compile(r"(~?[A-Za-z_]\w*)\s*(?:\(|\[|=|;|,|:(?!:))")


def declared_members(blanked: "_Blanked") -> list[tuple[str, str]]:
    """(class, name) of each name a class body declares at its own level: member functions, data members and
    using-declarations, read from every statement outside the inline bodies and nested types (a parameter name counts
    too, which only leaves a base_qual_call out)."""
    code, out = blanked(), []
    for offset, _, owner in blanked.bodies():
        brace = code.find("{", offset)
        close = _matching(code, brace) if brace >= 0 else -1
        at, level = brace + 1, []
        while 0 <= at < close:
            mark = code.find("{", at, close)
            stop = close if mark < 0 else mark
            level.append(code[at:stop])
            at = -1 if mark < 0 else _matching(code, mark) + 1
        out += [(owner, match[1]) for match in _DECLARED_NAME.finditer(" ".join(level))
                if match[1] not in ("public", "private", "protected")]
        out += [(owner, match[1]) for match in re.finditer(r"\busing\s+[\w:]*::(~?\w+)", " ".join(level))]
    return out


_NOT_TYPES = {"return", "case", "goto", "delete", "throw", "else", "sizeof", "new", "do"}


def _declares(text: str, name: str) -> bool:
    """Whether a parameter list and body declare a local or parameter called name: a type word, `*`, `&` or a
    template's `>`, then the name, then `;`, `=`, `,`, `[`, `)` or a range-for `:`."""
    pattern = r"(?:\b(\w+)(?:\s+|\s*[*&]+\s*)|(?<!-)>\s*)" + re.escape(name) + r"\s*(?:[;=,\[)]|:(?!:))"
    return any(match[1] not in _NOT_TYPES for match in re.finditer(pattern, text))


# not a call, `C::x::y` or `C::x<...>`; `C::x < y` and `c ? C::x : y` still count
_SELF_NAME = re.compile(r"(?<![\w:>.&~])([A-Za-z_]\w*)::(\w+)\b(?!\s*\(|\s*::|<)")


def self_qualified_names(blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, name) of each `C::x` that is not a call in the body of a member of C: a static member, an enumerator
    or a nested type named through the class the code is in, `m_name = TObjBoss7Dust::name;`. Left out: a pointer to
    member, `&C::x`; a longer name, `C::x::y`, `C::x<...>`; and a name the function also declares as a local or a
    parameter, which hides the member."""
    code, out = blanked(), []
    for d in blanked.defs():
        owner = d.owner
        if not owner or d.end <= d.open or owner + "::" not in code[d.open:d.end]:
            continue
        body = code[d.open:d.end]
        for match in _SELF_NAME.finditer(body):
            name = match[2]
            before = body[max(0, match.start() - 16):match.start()].rstrip()
            if match[1] != owner or name == owner or before.endswith("&"):   # &C::x is a pointer to member
                continue
            if _declares(code[d.params[0]:d.params[1] + 1] + body, name):
                continue
            out.append((blanked.line(d.open + match.start()), f"{owner}::{name}"))
    return out


def static_this_calls(blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, call) of each `C::f(this, ...)` in a member of C: a member written as a static that takes its object."""
    code, out = blanked(), []
    for d in blanked.defs():
        owner = d.owner
        if not owner or d.end <= d.open:
            continue
        for match in re.finditer(r"(?<![\w:])" + re.escape(owner) + r"::(~?\w+)\s*\(\s*(?:\(\s*[\w:]+\s*\*\s*\)\s*)?"
                                 r"this\s*[,)]", code[d.open:d.end]):
            if match[1] not in (owner, "~" + owner):
                out.append((blanked.line(d.open + match.start()), _normal(match[0])))
    return out


def self_params(rel: str, blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, declaration) of each `self` receiver in a C++ file: a member written as a C function."""
    if Path(rel).suffix.lower() not in CXX_FILES or "self" not in blanked.text:
        return []
    kept = blanked.kept()
    found = list(_SELF_PARAM.finditer(kept))
    if not found:
        return []
    line = _line_index(kept)
    return [(line(m.start()), _normal(m[0])) for m in found]


_SCALAR = (r"(?:(?:unsigned|signed)\s+)?(?:u8|s8|u16|s16|u32|s32|u64|s64|f32|f64|uaddr|saddr|int|char|short|long|"
           r"float|double|bool|BOOL|uintptr_t|intptr_t|size_t|unsigned|signed|void|vu8|vu16|vu32|vs32)")
_SCALAR_NAME = re.compile(_SCALAR + r"$")
# no r0-r2: under the PowerPC EABI r0 is scratch, r1 the stack pointer and r2 the SDA2 base, never a named local
_REGISTER = re.compile(r"\b(?:f(?:[0-9]|[12][0-9]|3[01])|r(?:[3-9]|[12][0-9]|3[01]))\b")
_TYPE_BEFORE = re.compile(r"\b(?:" + _SCALAR + r"|const|struct|class|[A-Z]\w*|[a-z]\w*_t)\s*[\*&]*\s*$")
_COMMA_BEFORE = re.compile(r",\s*[\*&]*\s*$")
_NOT_DECLARATOR = re.compile(r"\b(?:return|case|goto)\s*$")
_DECLARATION = re.compile(r"\s*(?:(?:static|const|register|volatile)\s+)*(?:" + _SCALAR + r"|[A-Z]\w*)\b[^();]*$")
_ASM_LINE = re.compile(r"^\s*(?!" + _SCALAR + r"\s)[a-z_][a-z0-9_]*\.?\s+[rf]\d+\s*,")   # fmr f30, f31
_ASM_BLOCK = re.compile(r"\basm\b[^;{]*\{")


def register_names(text: str, blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, declaration) of each local or parameter declared with a register's name (r3, f31) outside assembly:
    where m2c saw the value live, not what it is. Fields are left out (u16 f4; often names its offset)."""
    code = blanked()
    found = list(_REGISTER.finditer(code))
    if not found:
        return []
    defs = blanked.defs()
    in_scope = _inside(_outermost([(d.open, d.end) for d in defs]
                                  + [d.params for d in defs + blanked.prototypes()]))
    asm = []
    for match in _ASM_BLOCK.finditer(code):
        if not asm or match.start() >= asm[-1][1]:
            asm.append((match.start(), _matching(code, match.end() - 1)))
    in_asm = _inside(asm)
    lines = text.split("\n")
    out = []
    for m in found:
        before = code[max(0, m.start() - 60):m.start()]
        if not in_scope(m.start()) or in_asm(m.start()) or _NOT_DECLARATOR.search(before):
            continue
        if not _TYPE_BEFORE.search(before):
            # `f32 f30, f31;`: a comma counts only in a declaration statement
            start = max(code.rfind(c, 0, m.start()) for c in ";{}") + 1
            if not (_COMMA_BEFORE.search(before) and _DECLARATION.match(code, start, m.start())
                    and _DECLARATION.match(code[start:m.start()])):
                continue
        number = blanked.line(m.start())
        if _ASM_LINE.search(lines[number - 1]):
            continue
        out.append((number, _normal(lines[number - 1])))
    return out


_SIZE_ASSERT = re.compile(r"\btypedef\s+(?:char|int|u8|s8)\s+\w+\s*\[\s*\(?\s*[^;\]]*?\?\s*1\s*:\s*-\s*1\s*\)?\s*\]")
_SELF_ASSIGNED = re.compile(r"=\s*([A-Za-z_]\w*(?:\s*(?:->|\.)\s*[A-Za-z_]\w*|\[\s*\w+\s*\])*)\s*;")
# a volatile variable's declaration: `x = x;` on it is a load and a store, not a no-op
_VOLATILE = r"\b(?:volatile|v[us](?:8|16|32|64)|vf(?:32|64))\b"
_CONSTANT_TEST = re.compile(r"if\s*\(\s*(?:0|1|true|false|TRUE|FALSE)\s*\)|while\s*\(\s*(?:0|false|FALSE)\s*\)")


def _word(c: str) -> bool:
    return c.isalnum() or c == "_"


def no_ops(blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, statement) of each no-op: `x = x;`, `if (1)`, `while (0)` (a decompiler's or permuter's shape)."""
    code = blanked()
    out = []
    for m in _SELF_ASSIGNED.finditer(code):
        end = m.start()
        while end and code[end - 1].isspace():
            end -= 1
        start = end - len(m[1])
        if start >= 0 and code[start:end] == m[1] and \
                not (start and (_word(code[start - 1]) or code[start - 1] in ".>*")) and \
                not re.search(_VOLATILE + r"[^;{}()*]*\b" + re.escape(m[1]) + r"\s*[;=,\[]", code):
            out.append((start, _normal(code[start:m.end()])))
    for m in _CONSTANT_TEST.finditer(code):
        if not (m.start() and _word(code[m.start() - 1])):
            out.append((m.start(), _normal(m[0])))
    found = [(blanked.line(at), text) for at, text in sorted(out)]
    if "extern" in code:
        kept = blanked.kept()
        line = _line_index(kept)
        found += [(line(m.start()), 'extern "C" {}') for m in _EMPTY_EXTERN.finditer(kept)]
    return found


_EMPTY_EXTERN = re.compile(r'\bextern\s+"[^"\n]*"\s*\{\s*\}')


_BLOCK_EXTERN = re.compile(r"(?m)^[ \t]+extern[ \t]+[^;{}]*;")
_BLOCK_PROTOTYPE = re.compile(
    r"(?m)^[ \t]+(?:static[ \t]+)?(?:const[ \t]+)?(?:" + _SCALAR +
    r"|[A-Z]\w*)(?:[ \t]*\*+[ \t]*|[ \t]+)[A-Za-z_]\w*[ \t]*\([ \t]*(?:void|(?:const[ \t]+)?"
    r"(?:struct[ \t]+)?(?:" + _SCALAR + r"|[A-Z]\w*)[ \t]*[\*&]*(?:[ \t]*\w+)?(?:[ \t]*,[ \t]*(?:const[ \t]+)?"
    r"(?:struct[ \t]+)?(?:" + _SCALAR + r"|[A-Z]\w*)[ \t]*[\*&]*(?:[ \t]*\w+)?)*)?[ \t]*\)[ \t]*;")


_MACRO_CALL = re.compile(r"\(\s*[A-Z_][A-Z0-9_]*\s*\)\s*;")   # f(MACRO); is a call, not a prototype


def block_decls(text: str, blanked: "_Blanked", defined: Container[str]) -> list[tuple[int, str]]:
    """(line, declaration) of each prototype or `extern` declared inside a function body, of a name the file does
    not define (`defined`): it belongs in the header of the file that defines it."""
    code = blanked()
    found = list(_BLOCK_EXTERN.finditer(code)) if "extern" in text else []
    for open_, end in _outermost((d.open, d.end) for d in blanked.defs()):
        found += [m for m in _BLOCK_PROTOTYPE.finditer(code, open_, end) if not _MACRO_CALL.search(m[0])]
    if not found:
        return []
    inside = _in_bodies(blanked)
    out = []
    for m in found:
        lead = m.start() + len(m[0]) - len(m[0].lstrip())
        if not inside(lead) or _EXTERN_C.match(text, lead):
            continue
        names = [_declared(piece[:equals[0]] if equals else piece)
                 for piece in _declarators(m[0].strip().rstrip(";")) for equals in [_top_level(piece, "=")]]
        if not all(name and name[0] in defined for name in names):
            out.append((blanked.line(lead), _normal(m[0])))
    return sorted(out)


def local_decls(text: str, blanked: "_Blanked") -> list[tuple[int, str]]:
    """local_decl: prototypes and externs at file scope and in function bodies of names the file does not define."""
    found, defined = local_decl_debt(text, blanked(), blanked.defs())
    return sorted(found + block_decls(text, blanked, defined))


# --- functions kept as void *, static initializers, prototypes in more than one header ---------------------------
# A function stored in a void * field or variable loses its type: the call site casts it back to whatever it
# guesses. Which names are functions is known only over the whole tree, so a file keeps its candidates and
# relations() judges them.

_QUALIFIED = r"((?:[A-Za-z_]\w*\s*::\s*)*[A-Za-z_]\w*)"
_VOID_FUNCTION = re.compile(r"\(\s*(?:const\s+)?void\s*\*\s*\)\s*&?\s*" + _QUALIFIED + r"\b(?!\s*(?:[(\[.]|->|::))")
_FIELD_STORE = re.compile(r"(?:->|(?<![.\w])\.)\s*([A-Za-z_]\w*)\s*=(?!=)\s*&?\s*" + _QUALIFIED + r"\s*;")
_VOID_VARIABLE = re.compile(r"\bvoid\s*\*\s*(?:const\s+)?[A-Za-z_]\w*\s*=\s*&?\s*" + _QUALIFIED + r"\s*[;,]")
_VOID_TABLE = re.compile(r"\bvoid\s*\*\s*(?:const\s+)?\w+\s*(?:\[[^\]\n]*\]\s*)+=\s*\{")   # void_table, hand_vtable
_STATIC_INIT = re.compile(r'__declspec\s*\(\s*section\s+"\.ctors"\s*\)')
_FIELD_DECL = re.compile(r"\s*(?:(?:const|volatile|mutable)\s+)*(?:(?:struct|class|union|enum)\s+)?"
                         r"([A-Za-z_][\w:]*)\s*([*&\s]*?)\s*(?:const\s+)?([A-Za-z_]\w*)\s*(?:\[[^\]]*\]\s*)*(?::\s*\w+\s*)?")
_FUNCTION_POINTER = re.compile(r"\(\s*\*\s*(?:const\s+)?([A-Za-z_]\w*)\s*\)\s*\(")


def _void_casts_skipped(text: str, code: str, blanked: "_Blanked"):
    """offset -> whether other checks count a (void *) cast there: tables of void pointers (void_table,
    hand_vtable), .ctors entries (static_init) and call arguments (void_arg, by line)."""
    spans = [(m.end() - 1, _matching(code, m.end() - 1)) for m in _VOID_TABLE.finditer(code)]
    spans += [(m.start(), code.find(";", m.end())) for m in _STATIC_INIT.finditer(text)]
    inside = _inside(_outermost(spans))
    args = {(line, found) for line, found in void_args(blanked)}
    return lambda offset, found: inside(offset) or (blanked.line(offset), found) in args


def void_function_candidates(text: str, blanked: "_Blanked") -> list[tuple[str, str, str, int]]:
    """(name, field or "", finding text, line) of each place a name may be a function kept as void *: a
    `(void *)name` cast, `void *p = name;`, and `->field = name;` (judged against the fields declared void *)."""
    if "void" not in text and "=" not in text:
        return []
    code, out = blanked(), []
    if "void" in text:
        skipped = _void_casts_skipped(text, code, blanked)
        for match in _VOID_FUNCTION.finditer(code):
            if not skipped(match.start(), _normal(match[0])):
                out.append((re.sub(r"\s+", "", match[1]), "", _normal(match[0]), blanked.line(match.start())))
        for match in _VOID_VARIABLE.finditer(code):
            if not skipped(match.start(), ""):
                out.append((re.sub(r"\s+", "", match[1]), "", _normal(match[0].rstrip(";,")),
                            blanked.line(match.start())))
    for match in _FIELD_STORE.finditer(code):
        out.append((re.sub(r"\s+", "", match[2]), match[1], _normal(match[0].rstrip(";")),
                    blanked.line(match.start())))
    return out


def member_types(blanked: "_Blanked") -> tuple[set[str], set[str]]:
    """(fields declared void *, fields declared with any other type) of the classes in a file."""
    if not blanked.bodies():
        return set(), set()
    code, void, other = blanked(), set(), set()
    for offset, _, _ in blanked.bodies():
        brace = code.find("{", offset)
        for piece in re.split(r"[;{}]", code[brace + 1:_matching(code, brace)]):
            piece = _ACCESS.sub("", piece)
            pointer = _FUNCTION_POINTER.search(piece)
            if pointer:
                other.add(pointer[1])
                continue
            if "(" in piece or "=" in piece or "," in piece:
                continue
            found = _FIELD_DECL.fullmatch(piece)
            if found and found[1] not in ("typedef", "return", "using", "friend"):
                (void if found[1] == "void" and found[2].strip() == "*" else other).add(found[3])
    return void, other


def static_inits(text: str, blanked: "_Blanked") -> list[tuple[int, str]]:
    """static_init: (line, entry) of each pointer placed in .ctors by hand. The compiler writes a unit's static
    initializer (__sinit_<unit>) and its .ctors entry from the file's global constructors and initialized data."""
    code, out = blanked(), []
    for match in _STATIC_INIT.finditer(text):
        if code[match.start():match.start() + 10] == "__declspec":   # not in a comment
            end = code.find(";", match.end())
            entry = code[match.end():end].split("=", 1)[-1]
            out.append((blanked.line(match.start()), _normal(c_casts(entry).replace("(void *)", " "))))
    return out


def extern_c_defined(text: str, blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, name) of each free function a C++ source file defines under `extern "C"` (a member keeps C++ linkage
    wherever it is defined)."""
    out = []
    for lead, head, body, _ in _extern_c_heads(text, blanked()):
        found = _declared(head) if body else None
        if (found and found[1] and not re.search(r"::\s*~?" + found[0] + r"\s*\(", head)
                and not re.match(r'extern\s*"C\+\+"', text[lead:lead + 16])):
            out.append((blanked.line(lead), found[0]))
    return out


_STANDARD_HEADERS = {"assert.h", "ctype.h", "errno.h", "float.h", "limits.h", "locale.h", "math.h", "setjmp.h",
                     "signal.h", "stdarg.h", "stddef.h", "stdint.h", "stdio.h", "stdlib.h", "string.h", "time.h",
                     "wchar.h", "wctype.h", "inttypes.h", "stdbool.h", "iso646.h", "fenv.h", "complex.h", "tgmath.h"}


def _param_types(code: str, span: tuple[int, int]) -> tuple[str, ...]:
    """The parameter types of the list whose parentheses are at span, names, defaults and tags dropped."""
    inner = code[span[0] + 1:span[1]]
    if inner.strip() in ("", "void"):
        return ()
    out = []
    for piece in _declarators(inner):
        equals = _top_level(piece, "=")
        piece = piece[:equals[0]] if equals else piece
        found = _declared(piece)
        if found and not found[1] and found[0] not in _NOT_A_NAME:
            at = piece.rfind(found[0])
            piece = piece[:at] + piece[at + len(found[0]):]
        piece = re.sub(r"\b(?:struct|class|union|enum)\s+", "", piece)
        out.append(re.sub(r"\s*([*&,()\[\]])\s*", r"\1", " ".join(piece.split())))
    return tuple(out)


def _conditional_arms(kept: str) -> list[tuple[tuple[int, int], ...]]:
    """Per line (index line - 1), the enclosing #if groups as (group, arm) pairs, outermost first; arm 0 is the
    #if's own text, each #elif or #else starts the next one."""
    out, stack, groups = [], [], 0
    for text in kept.split("\n"):
        directive = re.match(r"\s*#\s*(\w+)", text)
        word = directive.group(1) if directive else ""
        if word in ("if", "ifdef", "ifndef"):
            groups += 1
            stack.append((groups, 0))
        elif word in ("elif", "else") and stack:
            stack[-1] = (stack[-1][0], stack[-1][1] + 1)
        elif word == "endif" and stack:
            stack.pop()
        out.append(tuple(stack))
    return out


def free_prototypes(blanked: "_Blanked") -> list[tuple[str, int, tuple[str, ...]]]:
    """(name, line, parameter types) of each free function a header declares without defining: not a member, not
    in a namespace, not static (each unit has its own), not a typedef or a macro invocation. A prototype in an
    #elif or #else arm is the same declaration as one of its name in an earlier arm of that #if (a compiler sees
    one of them), so only the first is kept."""
    code, out = blanked(), []
    arms, seen = None, set()
    for d in blanked.prototypes():
        if d.in_class or d.scope or "::" in d.name or _MACRO_NAME.fullmatch(d.name):
            continue
        start = max(code.rfind(c, 0, d.params[0]) for c in ";{}") + 1
        head = _drop_attributes(code[start:d.params[0]])
        if re.search(r"\b(?:typedef|static|template|using|friend)\b", head) or "operator" in d.name:
            continue
        line = blanked.line(d.params[0])
        if arms is None:
            arms = _conditional_arms(blanked.kept())
        enclosing = arms[line - 1] if line - 1 < len(arms) else ()
        seen.update((d.name, group, arm) for group, arm in enclosing)
        if any((d.name, group, earlier) in seen for group, arm in enclosing for earlier in range(arm)):
            continue
        out.append((d.name, line, _param_types(code, d.params)))
    return out


def _public(rel: str) -> bool:
    """A library header others include (under an include directory), not one private to the library's sources."""
    return "include" in Path(rel).parts[:-1]


def _unit_folder(rel: str) -> tuple[str, ...]:
    """The folder of a file as units are named: under src/ or include/ for the game, under middleware/<library>/src/ or
    middleware/<library>/include/<library>/ for the middleware."""
    parts = Path(rel).parent.parts
    if parts[0] == "middleware" and len(parts) >= 3:
        return parts[3:] if parts[2] == "src" else parts[4:]
    return parts[1:]


def _middleware_header(rel: str) -> bool:
    """A middleware library's public header (middleware/<library>/include/): the copy of a prototype that stays."""
    return any(rel.startswith(f"middleware/{folder}/include/") for folder in MIDDLEWARE_FOLDERS)


def repeated_prototypes(files: dict[str, list[tuple[str, int, tuple[str, ...]]]],
                        library: dict[str, list[tuple[str, int, tuple[str, ...]]]],
                        config: "Config | None") -> dict[str, list[Finding]]:
    """duplicate_decl by file: each copy of a free function's prototype after the one that stays, the copies being
    those with the same parameter types or, when symbols.txt has one function by the name (no overloads), any.
    The copy that stays is a library's own (a public library header), else the C library's (a header named like
    one, which is never counted: each runtime has its own), else the one in the header named after the unit
    defining the function, else one in the defining unit's component (a public header before a private one, then
    the nearest folder), else the first by path. Files are the counted headers; library holds the public library
    headers' prototypes."""
    places = collections.defaultdict(list)   # name -> [(home rank, path, line, types, counted)]
    for rel, found in [*files.items(), *((rel, found) for rel, found in library.items() if _public(rel))]:
        for name, line, types in found:
            places[name].append((rel, line, types, rel in files))
    out = collections.defaultdict(list)
    for name, copies in places.items():
        if len(copies) < 2 or not any(counted for *_, counted in copies):
            continue
        symbols, units = config.functions(name) if config else ((), ())
        stems = {Path(unit).stem for unit in units}
        homes = [Path(unit).parent.parts for unit in units]

        def rank(copy):
            rel, line, _, counted = copy
            folder = _unit_folder(rel)
            near = max((len(list(itertools.takewhile(lambda pair: pair[0] == pair[1], zip(folder, home))))
                        for home in homes), default=0)
            return (counted, not _middleware_header(rel), Path(rel).name not in _STANDARD_HEADERS,
                    Path(rel).stem not in stems,
                    near == 0, not rel.startswith("include/"), -near, rel, line)

        sets = [sorted(copies, key=rank)] if len(symbols) == 1 else \
            [sorted(group, key=rank) for group in _by_types(copies).values()]
        for group in sets:
            home = group[0]
            for rel, line, _, counted in group[1:]:
                if counted and Path(rel).name not in _STANDARD_HEADERS:
                    where = "again in this header" if rel == home[0] else f"also in {Path(home[0]).name}"
                    out[rel].append(Finding("duplicate_decl", f"{name} ({where})", line))
    return out


def _by_types(copies: list) -> dict[tuple[str, ...], list]:
    groups = collections.defaultdict(list)
    for copy in copies:
        groups[copy[2]].append(copy)
    return groups


# --- parameter names, compared across files ----------------------------------------------------------------------
# A prototype pairs with the one definition of the same qualified name and parameter count. A parameter named by a
# placeholder on one side and a real name on the other is debt (param_name_split).

LIBRARY_ROOTS = ("libs",)   # read to pair a prototype with its definition; only MIDDLEWARE_ROOTS are counted
_PARAM_PLACEHOLDER = re.compile(
    r"^_*(?:[a-z]?arg_?\d+|a\d+|param_?\d+|p\d+|var_?[rf]?\d+\w*|temp_\w+|tmp_?\d*|sp[0-9A-Fa-f]+"
    r"|pad_?\w*|unk\w*|lbl_\w*|field_?[0-9A-Fa-f]+\w*|m_[0-9A-Fa-f]+|local_(?:res)?[0-9A-Fa-f]+|r\d+|f\d+|v\d+"
    r"|ptr_?\d*|unused\w*|\w*_[0-9A-Fa-f]{6,8}|[A-Za-z]|saved_r\d+|in_r\d+|in_f\d+)$")


def _placeholder(name: str, other: str) -> bool:
    """A decompiler-style parameter name (arg0, param_1, unk_4, a lone letter). A letter that starts the other
    side's real name abbreviates it (x / xPos) and is a name."""
    name, other = name.rstrip("_"), other.rstrip("_")
    return bool(_PARAM_PLACEHOLDER.match(name)) and (len(name) > 1 or not other.lower().startswith(name.lower())
                                                     or bool(_PARAM_PLACEHOLDER.match(other)))


def _param_names(code: str, span: tuple[int, int], line) -> tuple[tuple[str, int], ...]:
    """(name or "", line) of each parameter in the list whose parentheses are at span."""
    inner = code[span[0] + 1:span[1]]
    if inner.strip() in ("", "void"):
        return ()
    out, commas = [], _top_level(inner, ",")
    for a, b in zip([0, *(i + 1 for i in commas)], [*commas, len(inner)]):
        piece = inner[a:b]
        equals = _top_level(piece, "=")
        found = _declared(piece[:equals[0]] if equals else piece)
        name = found[0] if found and not found[1] and found[0] not in _NOT_A_NAME else ""
        out.append((name, line(span[0] + 1 + a + len(piece) - len(piece.lstrip()))))
    return tuple(out)


def signatures(blanked: "_Blanked") -> list[tuple[bool, str, tuple[tuple[str, int], ...]]]:
    """(is a definition, qualified name, parameters) of each function prototype and definition in a file."""
    code = blanked()
    return [(definition, f"{d.scope}::{d.name}" if d.scope else d.name, _param_names(code, d.params, blanked.line))
            for definition, found in ((True, blanked.defs()), (False, blanked.prototypes())) for d in found]


def param_names(files: Iterable[tuple[str, list]], counted: Container[str]) -> dict[str, list[Finding]]:
    """param_name_split by the file holding the line to fix (the placeholder's), for files in `counted`."""
    defined, declared = collections.defaultdict(list), collections.defaultdict(list)
    for rel, sigs in files:
        for definition, name, params in sigs:
            (defined if definition else declared)[(name, len(params))].append((rel, params))
    out: dict[str, list[Finding]] = collections.defaultdict(list)
    seen = set()
    for key, prototypes in declared.items():
        if len(defined.get(key, ())) != 1:
            continue
        def_rel, def_params = defined[key][0]
        for rel, params in prototypes:
            for (dn, dl), (fn, fl) in zip(params, def_params):
                if not dn or not fn or dn == fn:
                    continue
                weak = [n for n, o in ((dn, fn), (fn, dn)) if _placeholder(n, o)]
                if len(weak) != 1:
                    continue
                site, line, good, other, other_line = (rel, dl, fn, def_rel, fl) if weak[0] == dn else \
                    (def_rel, fl, dn, rel, dl)
                if site not in counted or (site, line, weak[0], good) in seen or \
                        len(weak[0]) == 1 and Path(site).name in _STANDARD_HEADERS:   # ISO C's names: memcmp(s1, s2, n)
                    continue
                seen.add((site, line, weak[0], good))
                where = f"{other.rsplit('/', 1)[-1]}:{other_line}"
                out[site].append(Finding("param_name_split", f"{weak[0]} ({good} at {where})", line))
    return dict(out)


_PARTNER_LINE = re.compile(r":\d+\)$")


def identity(f: Finding) -> tuple[str, str, str]:
    """What a finding is matched by between revisions: (key, text, the line it is on), less a partner's line (other
    edits move it). The line makes a moved finding cancel and a new one count: `(saddr)this` reads the same on every
    line that has it."""
    text = _PARTNER_LINE.sub(")", f.text) if f.key == "param_name_split" else f.text
    return f.key, text, f.context


def _in_context(found: Iterable[Finding], text: str) -> list[Finding]:
    """found, each with the source line it is on, whitespace collapsed."""
    lines = text.split("\n")
    return [dataclasses.replace(f, context=" ".join(lines[f.line - 1].split()) if 0 < f.line <= len(lines) else "")
            for f in found]


# Checks a parser judges in one file: key -> (path, text, blanked: _Blanked) -> [(line, finding text)].


# --- expression shapes the decompiler leaves ------------------------------------------------------------------------
# m2c spells a mask, a test or a value the way the instructions compute it, not the way the source states it. Where
# the direct form compiles differently, the original's form is the shape, and KEPT_FORMS lists its line and why.

_COMPLEMENT_MASK = re.compile(r"(?<!&)&=?\s*0[xX](FF[0-9A-Fa-f]{6})[uU]?\b")


def complement_masks(blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, mask) of each `& 0xFFFFFEFF` and `&= 0xFFFFFFE0`: a 32-bit mask whose top byte is all ones, spelled as
    the bits it keeps instead of the bits it clears. A mask whose cleared bits are whole bytes (`& 0xFFFF00FF`, a
    colour channel or a byte field) and all-ones are not counted."""
    out = []
    for match in _COMPLEMENT_MASK.finditer(blanked()):
        cleared = ~int(match[1], 16) & 0xFFFFFFFF
        if any(((cleared >> shift) & 0xFF) not in (0, 0xFF) for shift in (0, 8, 16, 24)):
            out.append((blanked.line(match.start()), _normal(match[0])))
    return out


_YODA_FLOAT = re.compile(r"(?:[(,?:;{]|&&|\|\||(?<![=!<>+\-*/%&|^])=|\breturn)\s*(-?\d+\.\d*(?:[eE][-+]?\d+)?[fF]?)"
                         r"\s*([=!]=)\s*(?=[A-Za-z_(*&!~]|-\s*[A-Za-z_(])")


def yoda_float_cmps(blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, test) of each float literal on the left of `==` or `!=` with a value on the right: `0.0f == x`,
    `(1.0f != get_scale())`. An ordered compare, `0.0f < x`, is not counted: CW's fcmpo takes its operands in the
    order written, so the literal-first form is the original's where it stands."""
    return [(blanked.line(m.start(1)), f"{m[1]} {m[2]}") for m in _YODA_FLOAT.finditer(blanked())]


_TERNARY_BOOL = re.compile(r"\?\s*(?:(?:1|true)\s*:\s*(?:0|false)|(?:0|false)\s*:\s*(?:1|true))(?![\w.])")
_ARITHMETIC_NEXT = re.compile(r"\s*(?:<<|>>|[-+*/%^<>]|&(?!&)|\|(?!\|))")


def ternary_bools(blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, choice) of each `c ? 1 : 0`, `c ? 0 : 1` or `c ? true : false` whose value is used whole: a statement's
    value, an argument or a condition. One used in arithmetic (`(c ? 1 : 0) + n`) or as a case label is a number and
    is not counted."""
    code, out = blanked(), []
    for match in _TERNARY_BOOL.finditer(code):
        after = code[match.end():].lstrip()[:1]
        if after not in (";", ")", ","):
            continue
        if after == ")":
            close = code.index(")", match.end())
            depth, at = 0, match.start()
            while at > 0:   # the ( that closes here, and what stands before it
                at -= 1
                if code[at] == ")":
                    depth += 1
                elif code[at] == "(":
                    if not depth:
                        break
                    depth -= 1
                elif code[at] in ";{}" and not depth:
                    break
            head = code[max(0, at - 16):at].rstrip()
            call = re.search(r"[\w\]]$", head) and not re.search(r"\b(?:if|while|return|switch)$", head)
            if not call and _ARITHMETIC_NEXT.match(code, close + 1):
                continue
        start = max(code.rfind(";", 0, match.start()), code.rfind("{", 0, match.start()),
                    code.rfind("}", 0, match.start()))
        if re.match(r"\s*case\b(?:[^:]|::)*$", code[start + 1:match.start()]):
            continue
        out.append((blanked.line(match.start()), _normal(match[0])))
    return out


_FLAG_VAR_BOOL = re.compile(r"(?<![\w.>])(\w+)\s*=\s*(0|1|false|true)\s*;\s*if\s*\(([^;{}]*)\)\s*(\{)?\s*"
                            r"\1\s*=\s*(0|1|false|true)\s*;\s*(?(4)\}\s*)return\s+\1\s*;")


def flag_var_bools(blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, statement) of each truth value built in a local and returned: `r = 0; if (c) { r = 1; } return r;`
    (or 1 then 0). The function returns the test."""
    out = []
    for match in _FLAG_VAR_BOOL.finditer(blanked()):
        if {match[2], match[5]} in ({"0", "1"}, {"false", "true"}):
            out.append((blanked.line(match.start()), f"{match[1]} = {match[2]}; if (...) {match[1]} = {match[5]};"))
    return out


_EMPTY_THEN = re.compile(r"\bif\s*\((?:[^()]|\((?:[^()]|\([^()]*\))*\))*\)\s*\{\s*\}\s*else\b")


def empty_thens(blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, head) of each `if (c) { } else`: an empty branch taken so the other runs under the opposite test."""
    return [(blanked.line(m.start()), "if (...) { } else") for m in _EMPTY_THEN.finditer(blanked())]


def bare_block_bodies(blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, function) of each function body that opens with a bare block, `void f() { { ... } }`: the braces
    group nothing."""
    code = blanked()
    return [(blanked.line(d.open), d.name) for d in blanked.defs()
            if d.end > d.open and re.match(r"\s*\{", code[d.open + 1:d.end])]


_DEST_CAST = re.compile(r"(?:^|(?<=[;{}:]))\s*([A-Za-z_]\w*)\s*=\s*\(\s*((?:unsigned|signed)\s+\w+|\w+)\s*\)\s*\(",
                        re.M)
_FLOAT_TERM = re.compile(r"\d\.\d*|\d[eE][-+]?\d|\b(?:f32|f64|float|double)\b|\bsqrt|\bsin|\bcos|\batan|\bfabs"
                         r"|RADIANS|ANGLE|ratio|frand|lerp")


def dest_cast_assigns(blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, statement) of each `x = (T)(e);` where x is a local, parameter or file-scope integer declared as T in
    the file and e is integer arithmetic: the assignment converts to T anyway. Operands with a float term, or with a
    name the function declares as a pointer, an array or a float, are not counted (that conversion stays explicit)."""
    code, out, known = blanked(), [], None
    for match in _DEST_CAST.finditer(code):
        kind = " ".join(match[2].split())
        if kind not in _INT_RANGE:
            continue
        close = _parenthesis(code, match.end() - 1)
        if close is None or not re.match(r"\s*;", code[close + 1:]):
            continue
        operand = code[match.end():close]
        if _FLOAT_TERM.search(operand) or "=" in operand.replace("==", "").replace("!=", "").replace(
                "<=", "").replace(">=", ""):
            continue
        if known is None:
            known = {}
            for d in blanked.defs():
                if d.end > d.open and d.params[1] > d.params[0]:
                    known[(d.params[0], d.end)] = _declarations(code, d.params[0], d.end, (d.params,))
            known["*"] = _global_decls(code)
        scope = next((v for k, v in known.items() if k != "*" and k[0] <= match.start() < k[1]), {})
        found = scope.get(match[1]) or known["*"].get(match[1])
        if not found or found[1] or found[3] or " ".join(found[0].split()) != kind:
            continue
        names = set(re.findall(r"(?<![.>\w])[A-Za-z_]\w*", operand))
        typed = [scope.get(n) or known["*"].get(n) for n in names]
        if any(t and (t[1] or t[3] or " ".join(t[0].split()) not in _INT_RANGE) for t in typed):
            continue
        out.append((blanked.line(match.start(1)), _normal(code[match.start(1):close + 1])))
    return out


_SHIFT_MASK = r"\(\s*[\w>.\-]+\s*>>\s*(?:0x[0-9a-fA-F]+|\d+)\s*\)\s*&\s*(?:0x)?1\b"
_SHIFT_MASK_TESTS = (re.compile(r"\breturn\s+(" + _SHIFT_MASK + r")\s*;"),
                     re.compile(r"(?<![=!<>+\-*/%&|^])=\s*(" + _SHIFT_MASK + r")\s*;"),
                     re.compile(r"\b(?:if|while)\s*\(\s*(" + _SHIFT_MASK + r")\s*\)"),
                     re.compile(r"\(\s*(" + _SHIFT_MASK + r")\s*\)\s*\?"))


def shift_mask_tests(blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, test) of each single-bit test spelled as a shift and a mask, `(flags >> 8) & 1`, where the value is a
    truth value: returned, assigned, tested by if or while, or the condition of `?:`. One used as a number (an
    argument, an index, a term of a sum) is not counted."""
    code, out = blanked(), set()
    for pattern in _SHIFT_MASK_TESTS:
        out.update((blanked.line(m.start(1)), _normal(m[1])) for m in pattern.finditer(code))
    return sorted(out)


_TWO_STEP_BUILD = re.compile(r"(?<=[;{}:])[ \t]*\n(?:[ \t]*\n)*[ \t]*([A-Za-z_][\w>.\-\[\]]*)\s*=\s*"
                             r"([^;=\n{}]+);[ \t]*\n[ \t]*\1\s*(\|=|&=|\+=|<<=|\^=)\s*([^;\n]+);", re.M)


def two_step_builds(blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, statement) of each value built in two statements on consecutive lines, `x = a;` then `x |= b;` (or
    `&=`, `+=`, `<<=`, `^=`): `size = count; size <<= 2;`, `p = base; p += offset;`. The value is `x = a | b;`. A
    second step that reads x again is not counted."""
    out = []
    for match in _TWO_STEP_BUILD.finditer(blanked()):
        name = re.escape(match[1])
        if re.search(r"(?<![\w.>])" + name + r"(?!\w)", match[4]):
            continue
        out.append((blanked.line(match.start(1)), _normal(f"{match[1]} = {match[2]}; {match[1]} {match[3]} ...")))
    return out


# Lines where a shape's direct form compiles to other bytes, so the form written there is the original's and not
# debt: check -> reason -> file -> its lines. Re-key a file's lines when they move.
KEPT_FORMS: dict[str, dict[str, dict[str, str]]] = {
    "ternary_bool": {
        "the plain test compiles to other bytes: CW branches over li 1/li 0 for the ?:, and a returned test goes through bool (clrlwi)": {
            "middleware/avetcp/src/NetDhcp.c": "1017",
            "middleware/avetcp/src/PppVj.c": "108",
            "middleware/ginja/src/MotionContext.c": "289 300 314 339",
            "middleware/musyx/src/runtime/hw_aramdma.c": "44",
            "middleware/musyx/src/runtime/hw_dspctrl.c": "617 624",
            "middleware/musyx/src/runtime/synthmacros.c": "1239 1240 1783 1826",
            "src/pso/boss/darkfalz/TBoss4DarkFalz.cpp": "867 869",
            "src/pso/boss/dragon/TBoss1Dragon.cpp": "5256",
            "src/pso/boss/galgryphon/TBoss5Gryphon.cpp": "2632",
            "src/pso/boss/goldragon/TBoss8DragonLeaderPart.cpp": "174",
            "src/pso/boss/olgaflow/TBoss6CrushRock.cpp": "122",
            "src/pso/boss/olgaflow/TBoss6PlotFalz.cpp": "1050",
            "src/pso/boss/olgaflow/TBoss6Type1.cpp": "1574 1594",
            "src/pso/boss/olgaflow/TBoss6Type2.cpp": "1109 1869 1894",
            "src/pso/boss/volopt/TBoss3VoloptMonitor.cpp": "166",
            "src/pso/camera/TCameraCtrl.cpp": "1297",
            "src/pso/camera/TCamZelda.cpp": "565",
            "src/pso/enemy/dubchik/TObjEneDubchik.cpp": "184",
            "src/pso/enemy/gibon/TObjEneBm5GibonU.cpp": "322",
            "src/pso/enemy/lappy/TObjEneLappy.cpp": "335",
            "src/pso/enemy/morfos/TObjEneMorfos.cpp": "468",
            "src/pso/enemy/sorcerer/TObjEneRe4Bit.cpp": "128",
            "src/pso/enemy/wolf/TObjEneBm5Wolf.cpp": "263",
            "src/pso/item/TItemData.cpp": "91 481",
            "src/pso/item/item_create.cpp": "1048",
            "src/pso/item/shop/ShopWeaponStock.cpp": "444",
            "src/pso/network/TLobby.cpp": "1587 2550",
            "src/pso/network/TLobbyAutoReply.cpp": "26",
            "src/pso/network/TradeItemList.cpp": "127 773",
            "src/pso/network/protocol/subcommand_validation.cpp": "41 45 49 56 72 76 80 84 110 146 150 157 185 189 193 221 225 242 246 298 302 327 331 335 363 379 395 469 473 511 518 538 558 586 590 594 598 602 617 627 634 638 664 668 672 676 680",
            "src/pso/npc/TNpcPlayer.cpp": "1991",
            "src/pso/npc/TObjNpcEnemy.cpp": "195",
            "src/pso/object/TObjControl.cpp": "205",
            "src/pso/object/TObjWaitEntryHairMoveSim.cpp": "505",
            "src/pso/object/cave/TORainbowCave01.cpp": "61",
            "src/pso/object/door/TODoorCave01.cpp": "131",
            "src/pso/object/warp/TObjWarpBoss.cpp": "733",
            "src/pso/player/PhotonBlastResults.cpp": "416 417",
            "src/pso/player/PlayerTrapCounts.cpp": "140",
            "src/pso/player/TObjPlayer.cpp": "1227 1614 2140 4070 4510 4543 6231 6239",
            "src/pso/player/TObjPlayerActions.cpp": "349 367 1954",
            "src/pso/player/TObjPlayerTechniqueLevels.cpp": "108",
            "src/pso/player/TPlayerBattleCtrl.cpp": "279 905",
            "src/pso/player/TPlayerBattleCtrl4P.cpp": "257 851",
            "src/pso/player/ActionPalette.cpp": "201",
            "src/pso/player/TPlyOnCountOver.cpp": "626",
            "src/pso/quest/TQuestListVM.cpp": "771",
            "src/pso/quest/challenge/TChallenge4P.cpp": "92",
            "src/pso/render/AltModel.cpp": "23",
            "src/pso/system/MallocLoadFilePrc.cpp": "127 679",
            "src/pso/system/save/TSaveChCr.cpp": "136",
            "src/pso/ui/charcreate/TChCrLoadReq.cpp": "320",
            "src/pso/ui/chat/SymbolChatPreset.cpp": "217",
            "src/pso/ui/chat/TWindowChat.cpp": "476",
            "src/pso/ui/chat/TWindowSubSymbolChat.cpp": "988",
            "src/pso/ui/city/THunterGuildWarning.cpp": "106",
            "src/pso/ui/city/TShopWindowBase.cpp": "47",
            "src/pso/ui/font/TNECFontEORFunction.cpp": "385",
            "src/pso/ui/frontend/TAdChrSelASlotGC.cpp": "838",
            "src/pso/ui/frontend/TAdChrSelBSlotGC.cpp": "887",
            "src/pso/ui/frontend/TAdEnterBaseGC.cpp": "252",
            "src/pso/ui/frontend/TAdMultiSelGameModeGC.cpp": "295 300",
            "src/pso/ui/frontend/TAdPlyChrSelPlateGC.cpp": "107",
            "src/pso/ui/frontend/TAdSinglePlyChrSelectGC_CardSequence.cpp": "2747",
            "src/pso/ui/hud/TRaderMapCore.cpp": "506",
            "src/pso/ui/keyboard/KeyboardKeyState.cpp": "185 217 225 240",
            "src/pso/network/TPacket.cpp": "140",
            "src/pso/ui/window/KeyboardTextBuffer.cpp": "143 335",
            "src/pso/ui/window/TObjBagWarnWin.cpp": "226",
            "src/pso/ui/window/TObjSoloPlayWin.cpp": "107",
            "src/pso/ui/window/TWindowCtrl.cpp": "91 1163 1194",
            "src/pso/ui/window/TWindowCtrlMain.cpp": "308",
            "src/pso/ui/window/TWindowCtrlPlayer.cpp": "371",
            "src/pso/ui/window/TWindowFukidasi.cpp": "743 925 970 985 1084",
            "src/pso/ui/window/TWindowKeyBoardBase.cpp": "1061",
            "src/pso/ui/window/TWindowKeyBoardHard.cpp": "636 646",
            "src/pso/ui/window/TWindowMessagePage.cpp": "75",
            "src/pso/ui/window/TWindowSubItem.cpp": "674",
            "src/pso/weapon/shoot/TItemShoot.cpp": "144",
        },
        "int-valued ?: in an int function: CW emits cntlzw; srwi 5 for it, a returned test goes through bool (rlwinm)": {
            "src/pso/network/NetworkSettings.cpp": "53 131",
            "src/pso/network/protocol/subcommand_validation.cpp": "34 261 309 323 402 409 570 582",
            "src/pso/npc/TNpcPlayer.cpp": "2042",
            "src/pso/object/TOHealGeneral.cpp": "277",
            "src/pso/object/collision/TOSymbolchatColli.cpp": "148",
            "src/pso/player/TObjPlayer.cpp": "6241",
            "src/pso/quest/TQuestVmDownLoadServer.cpp": "383",
            "src/pso/system/GameModeQueries.cpp": "20",
            "src/pso/ui/charcreate/TCharaMaking.cpp": "568",
            "src/pso/ui/city/TCheckRoomSequence.cpp": "893",
            "src/pso/ui/frontend/TAdSinglePlyChrSelectGC_CardSequence.cpp": "2202 2219 2852 3063",
            "src/pso/ui/hud/TMainCursor.cpp": "586",
            "src/pso/ui/window/TWindowDD_WordSelect.cpp": "764",
            "src/pso/ui/window/TWindowHelpItem.cpp": "1293",
            "src/pso/ui/window/TWindowMenuMainMenu.cpp": "340",
            "src/pso/ui/window/TWindowItemString.cpp": "157",
        },
    },
    "flag_var_bool": {
        "int function: returning the test adds a clrlwi to the int local": {
            "src/pso/item/mag/TItemMag.cpp": "1394",
        },
    },
    "shift_mask_test": {
        "the mask test compiles to other bytes (another rlwinm sequence or size)": {
            "src/pso/boss/olgaflow/TBoss6Type1.cpp": "1833 1834",
            "src/pso/ui/window/TWindowHelpItem.cpp": "1132",
            "src/pso/ui/window/TWindowItemNumber.cpp": "45",
            "src/pso/ui/window/TWindowItemString.cpp": "158",
        },
    },
    "two_step_build": {
        "the one-statement form compiles to other bytes: CW keeps the first value in its own register or adds in another order": {
            "middleware/ask/src/AskNameCache.cpp": "75",
            "middleware/avetcp/src/NetApi.c": "443 537 829",
            "middleware/avetcp/src/NetBufferPool.c": "91",
            "middleware/avetcp/src/NetConfig.c": "158 452",
            "middleware/avetcp/src/NetEthernet.c": "217 287 345 352 390 424 433 451 481 499 508 569",
            "middleware/avetcp/src/NetHandlerTable.c": "137 153 169 185 204 223 242 291 309",
            "middleware/avetcp/src/NetIpv4.c": "403 521 675",
            "middleware/avetcp/src/NetIpv4Route.c": "61 163 664",
            "middleware/avetcp/src/NetIpv6.c": "638 719",
            "middleware/avetcp/src/NetIpv6Route.c": "224 525 686 1144 1168 1214 1270 1336 1404 1574",
            "middleware/avetcp/src/NetTcp.c": "64 729",
            "middleware/avetcp/src/NetTcpInput.c": "1135 1168 1206 1293 1353 1372 1397 1485 1575",
            "middleware/avetcp/src/NetUdp.c": "139 176 186 269",
            "middleware/avetcp/src/PppFraming.c": "1020 1147 1194 1196 1220 1222 1249 1256 1272 1274 1298 1300",
            "middleware/eth/src/eth.c": "513 517 561 585 691",
            "middleware/ginja/src/BoxSphereContact.c": "102 104",
            "middleware/ginja/src/ChunkModelDraw.c": "597 603",
            "middleware/modem/src/mdm.c": "260 285 671 854",
            "middleware/musyx/src/runtime/seq.c": "955 961",
            "middleware/musyx/src/runtime/snd_synthapi.c": "70 75 80",
            "middleware/musyx/src/runtime/synth.c": "172 237",
            "middleware/musyx/src/runtime/synthmacros.c": "460 467 1012 1073 1092",
            "src/pso/audio/SoundRequestVoice.cpp": "903",
            "src/pso/boss/barbaray/TBoss7DeRolLeC.cpp": "973",
            "src/pso/boss/barbaray/TBoss7LaserLight.cpp": "77",
            "src/pso/boss/darkfalz/TBoss4Type3.cpp": "146 150",
            "src/pso/boss/derolle/TBoss2DeRolLe.cpp": "860 1640 1644 1659",
            "src/pso/boss/derolle/TBoss2LaserLight.cpp": "71",
            "src/pso/boss/galgryphon/TBoss5GryphonLightningEff.cpp": "52",
            "src/pso/boss/galgryphon/TBoss5GryphonSnarl.cpp": "78",
            "src/pso/boss/olgaflow/TBoss6Rock.cpp": "337",
            "src/pso/effect/TEffIndirectCtrl.cpp": "278 344",
            "src/pso/enemy/AreaSoundRemap.cpp": "93",
            "src/pso/enemy/berura/TObjEneRe7Berura.cpp": "708 765 783",
            "src/pso/ui/hud/PlayTimeClock.cpp": "222",
            "src/pso/enemy/bringer/TObjEneDf2Bringer.cpp": "273",
            "src/pso/enemy/bringer/TObjEneDf2Bringer_Eff_TpAbsorb1.cpp": "109",
            "src/pso/enemy/dubchik/TObjEneDubchik.cpp": "1129",
            "src/pso/enemy/epsilon/TObjEneEpsilonBody.cpp": "118",
            "src/pso/enemy/epsilon/TObjEneEpsilonGuard.cpp": "119",
            "src/pso/enemy/gibbles/TObjEneGibbles.cpp": "269",
            "src/pso/enemy/panarms/TObjEnePanBARA.cpp": "494",
            "src/pso/enemy/recon/TObjEneRecobox.cpp": "274",
            "src/pso/enemy/saver/TObjEneSaver.cpp": "158",
            "src/pso/enemy/sinowzoa/TObjEneMe3SinowZoa.cpp": "906",
            "src/pso/enemy/sorcerer/TObjEneRe4Sorcerer.cpp": "252",
            "src/pso/enemy/stelth/TObjEneMe3Stelth.cpp": "884",
            "src/pso/item/mag/TItemMag.cpp": "1191",
            "src/pso/network/GuildCardRecord.cpp": "69",
            "src/pso/network/TLobby_Session.cpp": "104",
            "src/pso/object/TObjControl.cpp": "676",
            "src/pso/object/TObjLiveMonitor.cpp": "389 394",
            "src/pso/object/switch/TOChatSensor.cpp": "121",
            "src/pso/player/PlayerMotionArchive.cpp": "88",
            "src/pso/player/TObjPlayerActions.cpp": "3911",
            "src/pso/player/TPlayerBattleCtrl.cpp": "1046",
            "src/pso/player/TPlyOnCountOver.cpp": "705",
            "src/pso/quest/QuestOpcodeHandlers.cpp": "5497 5506",
            "src/pso/render/TPvrWave.cpp": "36",
            "src/pso/system/movie/MovieFramePack.cpp": "161 205",
            "src/pso/ui/chat/SymbolChatPreset.cpp": "212",
            "src/pso/ui/chat/TWindowSubSymbolChatFaceType.cpp": "126",
            "src/pso/ui/chat/TWindowSubSymbolChatParts.cpp": "171 215",
            "src/pso/ui/font/TFontSmallHelp.cpp": "116",
            "src/pso/ui/font/TNECFontEORFunction.cpp": "200 334 336 425 463 499",
            "src/pso/network/TPacket.cpp": "64",
            "src/pso/ui/window/TWindowBase.cpp": "135",
            "src/pso/ui/window/TWindowFukidasi.cpp": "379",
            "src/pso/ui/window/TWindowKeyBoardBase.cpp": "1139",
            "src/pso/ui/window/TWindowLockOn.cpp": "291",
            "src/pso/ui/window/WindowLayoutEntries.cpp": "118",
            "src/pso/weapon/TItemWpnHand.cpp": "56",
        },
    },
}


_KEPT_SIDE: list[dict] = []   # the KEPT_FORMS of the revision being scanned (see judged_by)


def _kept_lines(key: str, rel: str) -> set[int]:
    """The lines of rel that KEPT_FORMS lists for a check."""
    kept = _KEPT_SIDE[-1] if _KEPT_SIDE else KEPT_FORMS
    return {int(n) for files in kept.get(key, {}).values() for n in files.get(rel, "").split()}


def revision_kept_forms(repo: "Repo", rev: str) -> dict:
    """KEPT_FORMS as tools/source_quality.py lists it at rev. Its entries are line numbers of that revision's tree,
    so a base tree is judged by the base's own list (falling back to this file's when rev has none)."""
    import ast
    text = repo.read(rev, ["tools/source_quality.py"]).get("tools/source_quality.py", "")
    try:
        for node in ast.parse(text).body:
            target = node.target if isinstance(node, ast.AnnAssign) else \
                node.targets[0] if isinstance(node, ast.Assign) else None
            if isinstance(target, ast.Name) and target.id == "KEPT_FORMS":
                return ast.literal_eval(node.value)
    except (SyntaxError, ValueError):
        pass
    return KEPT_FORMS


def kept_files(kept: dict) -> dict[str, set[tuple[str, int]]]:
    """{file: {(check, line)}} of a KEPT_FORMS."""
    out: dict[str, set[tuple[str, int]]] = collections.defaultdict(set)
    for key, reasons in kept.items():
        for files in reasons.values():
            for rel, lines in files.items():
                out[rel] |= {(key, int(n)) for n in lines.split()}
    return out


@contextlib.contextmanager
def judged_by(repo: "Repo", rev: str):
    """Scan rev's files against rev's own KEPT_FORMS: its line numbers are that tree's, so another revision's list
    would miss its kept forms (counted as debt) and keep other lines. The working tree uses this file's list."""
    _KEPT_SIDE.append(KEPT_FORMS if rev == WORKTREE else revision_kept_forms(repo, rev))
    try:
        yield
    finally:
        _KEPT_SIDE.pop()


PARSED = {
    "extern_c": lambda rel, text, blanked: [] if "extern" not in text else
    [(where, f'extern "C" {name}') for where, name in extern_c_debt(text, blanked(), blanked.defs())],
    "local_decl": lambda rel, text, blanked: local_decls(text, blanked),
    "self_param": lambda rel, text, blanked: self_params(rel, blanked),
    "pad_access": lambda rel, text, blanked: pad_accesses(blanked),
    "size_assert": lambda rel, text, blanked: [] if "typedef" not in text else
    [(blanked.line(m.start()), _normal(m[0])) for m in _SIZE_ASSERT.finditer(blanked())],
    "string_cast": lambda rel, text, blanked: string_casts(text),
    "address_comment": lambda rel, text, blanked: address_comments(text),
    "register_name": lambda rel, text, blanked: register_names(text, blanked),
    "no_op": lambda rel, text, blanked: no_ops(blanked),
    "fp_contract": lambda rel, text, blanked: fp_contract_regions(rel, blanked),
    "address_ident": lambda rel, text, blanked: address_idents(blanked),
    "address_unit": lambda rel, text, blanked: [] if Path(rel).suffix.lower() in HEADER_SUFFIXES else
    address_unit(rel),
    "local_class": lambda rel, text, blanked: local_classes(rel, blanked),
    "dummy_local": lambda rel, text, blanked: dummy_locals(blanked) if "[" in text else [],
    "fake_array": lambda rel, text, blanked: fake_arrays(blanked) if "[" in text else [],
    "open_coded_inline": lambda rel, text, blanked: open_coded_inlines(rel, blanked) if "inline" in text else [],
    "repeat_define": lambda rel, text, blanked: repeat_defines(blanked) if text.count("define") > 1 else [],
    "volatile_pun": lambda rel, text, blanked: volatile_puns(rel, blanked) if "volatile" in text or "*)" in text
    else [],
    "goto": lambda rel, text, blanked: gotos(rel, blanked) if "goto" in text else [],
    "once_loop": lambda rel, text, blanked: once_loops(blanked) if "while" in text or "for" in text else [],
    "comma_expr": lambda rel, text, blanked: comma_exprs(blanked) if "," in text else [],
    "cntlzw_bool": lambda rel, text, blanked: cntlzw_bools(blanked) if "__cntlzw" in text else [],
    "int_double_cast": lambda rel, text, blanked: int_double_casts(blanked),
    "rvalue_addr": lambda rel, text, blanked: rvalue_addrs(blanked) if "&" in text else [],
    "endian_union": lambda rel, text, blanked: endian_unions(blanked) if "union" in text and "struct" in text else [],
    "pragma_balance": lambda rel, text, blanked: pragma_balance(blanked) if "pragma" in text else [],
    "repeat_cast": lambda rel, text, blanked: repeat_casts(blanked) if "*)" in text or "_cast" in text else [],
    "redundant_cast": lambda rel, text, blanked: redundant_casts(blanked),
    "void_value": lambda rel, text, blanked: void_values(blanked) if "void" in text else [],
    "pointer_as_int": lambda rel, text, blanked: pointers_as_int(blanked),
    "scalar_view": lambda rel, text, blanked: scalar_views(blanked) if "*)" in text or "_cast" in text else [],
    "scalar_deref": lambda rel, text, blanked: scalar_derefs(blanked) if "*)" in text else [],
    "value_offset": lambda rel, text, blanked: value_offsets(blanked) if "*)" in text else [],
    "void_arg": lambda rel, text, blanked: void_args(blanked) if "void" in text else [],
    "cast_macro": lambda rel, text, blanked: cast_macros(blanked) if "define" in text else [],
    "static_this": lambda rel, text, blanked: static_this_calls(blanked) if "this" in text and "::" in text else [],
    "self_qual_data": lambda rel, text, blanked: self_qualified_names(blanked) if "::" in text else [],
    "static_init": lambda rel, text, blanked: static_inits(text, blanked) if ".ctors" in text else [],
    "address_int": lambda rel, text, blanked: address_ints(rel, blanked) if "addr" in text else [],
    "byte_count": lambda rel, text, blanked: byte_counts(blanked) if "(" in text else [],
    "byte_view": lambda rel, text, blanked: byte_views(blanked) if "*)" in text or "_cast" in text else [],
    "byte_arg": lambda rel, text, blanked: byte_args(blanked) if "&" in text else [],
    "cast_chain": lambda rel, text, blanked: cast_chains(blanked) if "*)" in text or "_cast" in text else [],
    "zero_u": lambda rel, text, blanked: zero_us(blanked) if "0u" in text or "0U" in text or "0L" in text
    or "0l" in text else [],
    "self_cast_assign": lambda rel, text, blanked: self_cast_assigns(blanked) if "= (" in text else [],
    "paren_cast_ident": lambda rel, text, blanked: paren_casts(blanked) if ")(" in text or ") (" in text else [],
    "zero_multiply": lambda rel, text, blanked: zero_multiplies(blanked) if "0" in text else [],
    "byte_param_view": lambda rel, text, blanked: byte_param_views(blanked) if "*)" in text or "_cast" in text
    else [],
    "this_null": lambda rel, text, blanked: this_nulls(blanked) if "this" in text and not rel.endswith(".c")
    else [],
    "extern_c_member_def": lambda rel, text, blanked: extern_c_member_defs(text, blanked)
    if "extern" in text and "::" in text and Path(rel).suffix.lower() in CPP_SUFFIXES else [],
    "number_name": lambda rel, text, blanked: number_names(blanked),
    "vague_name": lambda rel, text, blanked: vague_names(blanked),
    "complement_mask": lambda rel, text, blanked: complement_masks(blanked) if "&" in text else [],
    "yoda_float_cmp": lambda rel, text, blanked: yoda_float_cmps(blanked) if "." in text else [],
    "ternary_bool": lambda rel, text, blanked: ternary_bools(blanked) if "?" in text else [],
    "flag_var_bool": lambda rel, text, blanked: flag_var_bools(blanked) if "return" in text else [],
    "empty_then": lambda rel, text, blanked: empty_thens(blanked) if "else" in text else [],
    "bare_block_body": lambda rel, text, blanked: bare_block_bodies(blanked) if "{" in text else [],
    "dest_cast_assign": lambda rel, text, blanked: dest_cast_assigns(blanked) if "= (" in text else [],
    "shift_mask_test": lambda rel, text, blanked: shift_mask_tests(blanked) if ">>" in text else [],
    "two_step_build": lambda rel, text, blanked: two_step_builds(blanked) if "=" in text else [],
}
# Checks judged over the whole tree (see relations()): they depend on more than one file, or on the config. A
# header named after an address (address_unit) counts only when no unit has its name, since one rename fixes both.
TREE_CHECKS = {"duplicate_class", "header_extern_c", "param_name_split", "address_unit", "misowned_member",
               "misplaced_unit", "overlay_type", "cross_cast", "void_function", "duplicate_decl", "extern_c_cxx",
               "decl_mismatch", "fn_cast", "sdk_types", "base_this_cast", "undefined_member", "duplicate_type",
               "call_cast", "self_qual_call", "base_qual_call"}


# --- declarations and function casts, judged over the whole tree ---------------------------------------------------
# A file's typing facts (typing_facts()) are the type names it declares, its free functions and variables as
# declared and defined, its class members' signatures and its casts to a function type; typing_relations() judges
# them over the tree: decl_mismatch and fn_cast.

# typedef R (*Name)(...); and typedef R (Class::*Name)(...);
_FN_TYPEDEF = re.compile(r"\btypedef\s+([^;{}()]*?)\(\s*(?:([A-Za-z_]\w*)\s*::\s*)?\*\s*([A-Za-z_]\w*)\s*\)\s*\(")
# the type a spelled cast names: R (*)(...) and R (Class::*)(...)
_SPELLED_FN = re.compile(r"\(\s*([^()]*?)\(\s*(?:[A-Za-z_]\w*\s*::\s*)?\*\s*\)\s*\(")
_NAME_CAST = re.compile(r"\(\s*([A-Za-z_]\w*)\s*\)\s*(?=[&\w(\-+~!])|\breinterpret_cast\s*<\s*([A-Za-z_]\w*)\s*>\s*\(")
# a cast spelled as a function pointer type: (void (*)(s32))handler
_SPELLED_FN_CAST = re.compile(r"\(\s*(?:const\s+)?[A-Za-z_][\w\s]*?[\s*&]*\(\s*(?:[A-Za-z_]\w*\s*::\s*)?\*\s*\)\s*"
                              r"\((?:[^()]|\([^()]*\))*\)\s*\)\s*(?=[&\w(])")
_CAST_OPERAND = re.compile(r"\s*(&\s*)?([A-Za-z_][\w:]*|-?\s*(?:0[xX][0-9A-Fa-f]+|\d+)[uUlL]*)")
_NULL_OPERAND = {"0", "NULL", "nullptr"}
_CALL_WORDS = _C_KEYWORDS | {"if", "while", "for", "switch", "return", "sizeof", "catch", "defined", "operator",
                             "alignof", "decltype", "typeof", "__typeof__", "case", "do", "else", "goto", "new",
                             "delete", "throw", "asm", "__asm__", "__attribute__", "__declspec"}
_CAST_LEAD = {"return", "case", "else", "do"}   # words a cast may follow
_ALL_CAPS_CALL = re.compile(r"\b[A-Z_][A-Z0-9_]*\s*\((?:[^()]|\([^()]*\))*\)")
_TYPE_DROP = re.compile(r"\b(?:struct|class|union|enum|register|typename|inline|__inline|extern|static|virtual|"
                        r"explicit|friend|asm|__asm|__asm__|auto)\b")
_BUILTIN = {"unsigned", "signed", "short", "long", "int", "char", "float", "double", "void", "bool", "wchar_t",
            "const", "volatile"}
_KR_AFTER = re.compile(r"\s*(?!(?:const|volatile|throw|noexcept|override|final|__attribute__|asm|__asm__)\b)"
                       r"[A-Za-z_]")
_CONDITION = re.compile(r"\s*#\s*(?:(ifdef|ifndef)\s+([A-Za-z_]\w*)|(if)\s+(!?)\s*(?:defined\s*\(?\s*)?"
                        r"([A-Za-z_]\w*|0|1)\s*\)?\s*$|(elif|else|endif)\b)")


def _conditions(kept: str) -> list[frozenset]:
    """Per line (index line - 1), the (macro, defined) pairs the enclosing #if arms assume: #ifdef X and #if X or
    defined(X) assume X, #ifndef X and the #else of #ifdef X assume it is not; any other condition assumes
    nothing. #if 0 arms assume ("0", True), which no compiler takes."""
    out, stack = [], []
    for text in kept.split("\n"):
        match = _CONDITION.match(text)
        if match and match[1]:
            stack.append([(match[2], match[1] == "ifdef")])
        elif match and match[3]:
            name = match[5]
            stack.append([("0", True)] if name == "0" and not match[4] else [] if name in ("0", "1")
                         else [(name, not match[4])])
        elif match and match[6] == "endif":
            if stack:
                stack.pop()
        elif match and match[6]:
            if stack:
                stack[-1] = [(name, not defined) for name, defined in stack[-1]] if match[6] == "else" \
                    and len(stack[-1]) == 1 else []
        elif re.match(r"\s*#\s*(?:if|elif)\b", text):
            stack.append([]) if re.match(r"\s*#\s*if\b", text) else (stack and stack.__setitem__(-1, []))
        out.append(frozenset(pair for arm in stack for pair in arm))
    return out


def _compatible(a: frozenset, b: frozenset) -> bool:
    """Two places a compiler can see in one build: no macro assumed defined at one and undefined at the other."""
    return not any((name, not defined) in b for name, defined in a)


_POINTER_TO_FUNCTION = re.compile(r"\(\s*(?:[A-Za-z_]\w*\s*::\s*)?\*\s*\)\s*\(")


def _type_text(text: str) -> str:
    """A type as written, keywords that do not change it dropped and spacing made canonical; a pointer to
    function's parameters lose their names."""
    text = _ALL_CAPS_CALL.sub(" ", _drop_attributes(text))
    text = _TYPE_DROP.sub(" ", text)
    found = _POINTER_TO_FUNCTION.search(text)
    if found:
        close = _parenthesis(text, found.end() - 1)
        if close is not None:
            inner = text[found.end():close]
            kinds = [] if inner.strip() in ("", "void") else \
                [p.strip() if p.strip() == "..." else (_without_name(p) or ("", _type_text(p)))[1]
                 for p in _declarators(inner)]
            text = text[:found.end()] + ",".join(kinds) + text[close:]
    return re.sub(r"\s*([*&,()\[\]])\s*", r"\1", " ".join(text.split()))


_TRAILING_MACRO = re.compile(r"(?<=[\w\])])(?:\s+[A-Z_][A-Z0-9_]+)+\s*$")   # s32 channel FRAME_ALIGN


def _without_name(piece: str) -> tuple[str, str] | None:
    """(name, type) of one declarator with its specifiers: the type is the text without the name. A macro word
    after the name (an alignment) is not part of it."""
    equals = _top_level(piece, "=")
    piece = piece[:equals[0]] if equals else piece
    trailing = _TRAILING_MACRO.search(piece)
    if trailing and len([n for n in _IDENTIFIER.findall(piece[:trailing.start()]) if n not in _C_KEYWORDS]) > 1:
        piece = piece[:trailing.start()]
    found = _declared(piece)
    if not found or found[0] in _NOT_A_NAME:
        return None
    at = piece.rfind(found[0])
    return found[0], _type_text(piece[:at] + " " + piece[at + len(found[0]):])


def _params(code: str, span: tuple[int, int]) -> tuple[str, ...]:
    inner = _ALL_CAPS_CALL.sub(" ", _drop_attributes(code[span[0] + 1:span[1]]))
    if inner.strip() in ("", "void"):
        return ()
    out = []
    for piece in _declarators(inner):
        if piece.strip() == "...":
            out.append("...")
            continue
        found = _without_name(piece)
        out.append(found[1] if found and found[1] else _type_text(piece))
    return tuple(out)


def _return_type(code: str, d: Definition) -> str:
    start = max(code.rfind(c, 0, d.params[0]) for c in ";{}") + 1
    head = _drop_attributes(code[start:d.params[0]])
    at = head.rfind(d.name.split("::")[-1])
    head = head[:at] if at >= 0 else head
    head = re.sub(r"\b(?:public|private|protected)\s*:", " ", head)
    return _type_text(head)


def typing_facts(rel: str, blanked: "_Blanked") -> dict:
    """The facts typing_relations() reads from one file (see the section comment)."""
    text, code = blanked.text, blanked()
    facts: dict = {"typedefs": [], "fn_types": [], "functions": [], "block_functions": [], "variables": [],
                   "casts": [], "spelled": [], "members": [], "c_functions": [], "call_casts": [],
                   "virtuals": virtual_members(blanked) if "virtual" in text else [],
                   "self_quals": self_qualified_calls(blanked) if "::" in text else [],
                   "base_quals": base_qualified_calls(blanked) if "::" in text else [],
                   "declared": declared_members(blanked) if blanked.bodies() else []}
    conditions = c_heads = None
    c_file = Path(rel).suffix.lower() == ".c"
    if "typedef" in text:
        for match in _FN_TYPEDEF.finditer(code):
            close = _parenthesis(code, match.end() - 1)
            if close:
                facts["fn_types"].append((match[3], _type_text(match[1]), _params(code, (match.end() - 1, close))))
    items: list[tuple[int, int, bool, bool]] = []
    _file_scope(text, code, 0, len(code), False, items)
    for begin, end, body, _ in items:
        if body:
            continue
        head = _ALL_CAPS_CALL.sub(lambda m: " " * len(m[0]), _drop_attributes(_unbraced(code[begin:end])))
        if not head.strip():
            continue
        typedef = re.match(r"\s*typedef\b", head)
        if not typedef and (re.match(r"\s*(?:template|using|namespace|static_assert|friend)\b", head)
                            or re.fullmatch(r"\s*(?:struct|class|union|enum)\s+\w+\s*", head)):
            continue
        rest = head[typedef.end():] if typedef else head
        pieces = _declarators(rest)
        first = _without_name(pieces[0])
        if first is None:
            continue
        lead = re.match(r"[^*&(\[]*", pieces[0])[0]
        lead = lead[:lead.rfind(first[0])] if first[0] in lead else lead
        declared = [first]
        for piece in pieces[1:]:
            found = _without_name(lead + " " + piece)
            if found:
                declared.append(found)
        if typedef:
            member = re.search(r"\(\s*[A-Za-z_]\w*\s*::\s*\*\s*([A-Za-z_]\w*)\s*\)", rest)
            if member:   # R (Class::*Name)(...): the name is inside
                declared = [(member[1], _type_text(rest[:member.start(1)] + rest[member.end(1):]))]
            facts["typedefs"] += [(name, kind) for name, kind in declared if kind and kind != name]
            continue
        if any(kind.endswith(")") and "(*)" not in kind and "(" in kind for _, kind in declared):
            continue   # a function's prototype: definitions() reads those
        extern = bool(re.match(r"\s*extern\b", rest)) and not _top_level(rest, "=")
        static = bool(re.search(r"\bstatic\b", lead))
        if conditions is None:
            conditions = _conditions(blanked.kept())
        line = blanked.line(begin + len(head) - len(head.lstrip()))
        if ("0", True) in conditions[line - 1]:
            continue
        for name, kind in declared:
            facts["variables"].append((name, not extern, static, kind, line, conditions[line - 1]))
    for is_def, found in ((True, blanked.defs()), (False, blanked.prototypes())):
        for d in found:
            if (d.in_class or d.scope or "::" in d.name) and "operator" not in d.name and d.owner \
                    and "(" in text:
                name = d.name.split("::")[-1]
                if name != d.owner and not name.startswith("~"):
                    ret = re.sub(r"(?:\s*[A-Za-z_]\w*\s*(?:<[^<>]*>\s*)?::\s*)+$", "", _return_type(code, d))
                    facts["members"].append((d.owner, name, ret, _params(code, d.params)))
            if d.in_class or d.scope or "::" in d.name or "operator" in d.name or _MACRO_NAME.fullmatch(d.name):
                continue
            start = max(code.rfind(c, 0, d.params[0]) for c in ";{}") + 1
            head = code[start:d.params[0]]
            if re.search(r"\b(?:typedef|template|using|friend)\b", head) \
                    or not is_def and _KR_AFTER.match(code, d.params[1] + 1, d.open):
                continue   # not a function, or an old-style definition's head
            if conditions is None:
                conditions = _conditions(blanked.kept())
            line = blanked.line(d.params[0])
            if ("0", True) in conditions[line - 1]:
                continue
            empty = not code[d.params[0] + 1:d.params[1]].strip()
            if c_heads is None:
                c_heads = [(lead, lead + len(head.strip())) for lead, head, _, _ in _extern_c_heads(text, code)
                           if not _EXTERN_CXX.match(text, lead)] if _EXTERN_C.search(text) else []
            if any(a <= d.params[0] < b for a, b in c_heads):
                facts["c_functions"].append((d.name, line))
            facts["functions"].append((d.name, is_def, bool(re.search(r"\bstatic\b", head)), _return_type(code, d),
                                       _params(code, d.params), line, conditions[line - 1], empty, c_file))
    for name, ret, params, at, empty in _block_prototypes(text, blanked):
        if conditions is None:
            conditions = _conditions(blanked.kept())
        line = blanked.line(at)
        if ("0", True) not in conditions[line - 1]:
            facts["block_functions"].append((name, False, False, ret, params, line, conditions[line - 1], empty,
                                             c_file))
    if "(" in text:
        arrays = _array_initializers(code) if "=" in code else []
        for match in _NAME_CAST.finditer(code):
            name = match[1] or match[2]
            if name in _BUILTIN or name in _CALL_WORDS:
                continue
            if match[1]:
                before = code[:match.start()].rstrip()
                word = re.search(r"[A-Za-z_]\w*$", before)
                if before.endswith((")", "]")) or word and word[0] not in _CAST_LEAD:
                    continue
                operand = _CAST_OPERAND.match(code, match.end())
            else:
                close = _parenthesis(code, match.end() - 1) or match.end()
                operand = _CAST_OPERAND.match(code[:close], match.end())
            what = (operand[1] or "").replace(" ", "") + operand[2].replace(" ", "") if operand else "(...)"
            if what in _NULL_OPERAND:
                continue
            facts["casts"].append((name, f"({name}){what}", blanked.line(match.start()),
                                   operand[2] if operand and not operand[2][:1].isdigit() else "",
                                   _element_of(arrays, match.start())))
        for match in _CALL_CAST.finditer(code):
            before = code[max(0, match.start() - 40):match.start()].rstrip()
            word = re.search(r"[A-Za-z_]\w*$", before)
            if before.endswith((")", "]")) or word and word[0] not in _CAST_LEAD or match[2] in _CALL_WORDS \
                    or re.sub(r"\W+$", "", match[1]).split()[-1] in _CALL_WORDS:
                continue
            facts["call_casts"].append((_type_text(match[1]), re.sub(r"\s+", "", match[2]),
                                        blanked.line(match.start())))
        for match in _SPELLED_FN_CAST.finditer(code):
            if _ADDRESS_OPERAND.match(code, match.end()):
                continue   # an address the code calls, `(void (*)(void))(uaddr)module->prolog`: not a function
            operand = _CAST_OPERAND.match(code, match.end())
            what = (operand[1] or "").replace(" ", "") + operand[2].replace(" ", "") if operand else "(...)"
            if what not in _NULL_OPERAND:
                kind = _SPELLED_FN.match(match[0])
                close = _parenthesis(match[0], kind.end() - 1) if kind else None
                signature = (_type_text(kind[1]), _params(match[0], (kind.end() - 1, close))) if close else None
                facts["spelled"].append((f"{_type_text(match[0])}{what}", blanked.line(match.start()), signature,
                                         operand[2] if operand and not operand[2][:1].isdigit() else ""))
    return facts


_ADDRESS_OPERAND = re.compile(r"\s*\(\s*(?:uaddr|uintptr_t|u32)\s*\)")
# a cast of a call of a free function, `(const char *)get_guild_text(index)`: the type and the function's name
_CALL_CAST = re.compile(r"\(\s*((?:const\s+)?(?:(?:unsigned|signed)\s+)?[A-Za-z_]\w*(?:\s+(?:int|long|char|short))?"
                        r"(?:\s*\*\s*(?:const\b\s*)?)*)\s*\)\s*([A-Za-z_]\w*(?:\s*::\s*[A-Za-z_]\w*)*)\s*\(")


def _block_prototypes(text: str, blanked: "_Blanked") -> list[tuple[str, str, tuple[str, ...], int, bool]]:
    """(name, return type, parameter types, offset, empty parameter list) of each function prototype declared inside
    a function body, `extern` and `extern "C"` ones included (the declarations block_decls() reads)."""
    code = blanked()
    found = list(_BLOCK_EXTERN.finditer(code)) if "extern" in text else []
    for open_, end in _outermost((d.open, d.end) for d in blanked.defs()):
        found += [m for m in _BLOCK_PROTOTYPE.finditer(code, open_, end) if not _MACRO_CALL.search(m[0])]
    if not found:
        return []
    inside, out = _in_bodies(blanked), []
    for m in found:
        lead = m.start() + len(m[0]) - len(m[0].lstrip())
        fn = re.match(r"([^;(){}=]*?)\b([A-Za-z_]\w*)\s*\(", code[lead:m.end()])
        if not inside(lead) or not fn or fn[2] in _CALL_WORDS:
            continue
        ret = _type_text(fn[1])
        open_ = lead + fn.end() - 1
        close = _parenthesis(code, open_)
        if ret and close is not None and code[close + 1:m.end()].strip() == ";":   # one declarator, a function
            out.append((fn[2], ret, _params(code, (open_, close)), lead, not code[open_ + 1:close].strip()))
    return out


# name[...] = {: the brace initializer of an array
_ARRAY_INIT = re.compile(r"\b([A-Za-z_]\w*)\s*(?:\[[^\[\]{};]*\]\s*)+=\s*\{")
_NESTING = re.compile(r"[(){}\[\],]")


def _array_initializers(code: str) -> list[tuple[int, int, str, list[int]]]:
    """(open, close, array name, offsets where each top-level element starts) of each array's brace initializer."""
    out = []
    for match in _ARRAY_INIT.finditer(code):
        open_ = match.end() - 1
        close, depth, starts = _matching(code, open_), 0, [open_ + 1]
        for mark in _NESTING.finditer(code, open_ + 1, close):
            c = mark[0]
            if c == "," and depth == 0:
                starts.append(mark.end())
            elif c != ",":
                depth += 1 if c in "({[" else -1
        out.append((open_, close, match[1], starts))
    return out


def _element_of(arrays: list[tuple[int, int, str, list[int]]], at: int) -> tuple[str, int, int] | None:
    """(array name, offset of its initializer, start of the element) of the array initializer element holding
    offset `at`, else None."""
    for open_, close, name, starts in arrays:
        if open_ < at < close:
            return name, open_, starts[bisect.bisect_right(starts, at) - 1]
    return None


def _builtin(words: list[str]) -> str:
    """One canonical spelling of a run of type keywords: unsigned int for unsigned, long for signed long int."""
    cv = sorted({w for w in words if w in ("const", "volatile")})
    base = [w for w in words if w not in ("const", "volatile")]
    if base:
        longs = base.count("long")
        unsigned = "unsigned" in base
        rest = {w for w in base if w not in ("unsigned", "signed", "long", "int", "short")}
        if rest == {"char"}:
            base = ["unsigned char"] if unsigned else ["signed char"] if "signed" in base else ["char"]
        elif rest:
            base = [("long " if longs else "") + " ".join(sorted(rest))]
        else:
            size = "short" if "short" in base else "long long" if longs > 1 else "long" if longs else "int"
            base = [("unsigned " if unsigned else "") + size]
    return " ".join(cv + base)


class _Types:
    """Types read the same however a unit spells them: each typedef name replaced by what it names (when the tree
    gives it one meaning), struct tags and builtin keywords made canonical."""

    def __init__(self, typedefs: Iterable[tuple[str, str]]):
        named = collections.defaultdict(set)
        for name, kind in typedefs:
            if not re.fullmatch(r"__\w+__", kind):   # a compiler's own (__SIZE_TYPE__) names nothing here
                named[name].add(kind)
        self.typedefs = {name: next(iter(kinds)) for name, kinds in named.items() if len(kinds) == 1}
        self.memo: dict[str, str] = {}
        for _ in range(2):   # a name typedef'd twice the same way (short int, signed short) has that meaning
            for name, kinds in named.items():
                if name not in self.typedefs and len({self.canon(kind) for kind in kinds}) == 1:
                    self.typedefs[name] = self.canon(next(iter(kinds)))
            self.memo = {}

    def canon(self, kind: str) -> str:
        if kind in self.memo:
            return self.memo[kind]
        out = kind
        for _ in range(8):
            new = _IDENTIFIER.sub(lambda m: self._expand(m[0], out, m.start(), m.end()), out)
            if new == out:
                break
            out = new
        tokens = re.findall(r"[A-Za-z_]\w*|\[[^\]]*\]|\.\.\.|[^\sA-Za-z_]", out)
        words, parts = [], []
        for token in tokens + [""]:
            if token in _BUILTIN:
                words.append(token)
                continue
            if words:
                parts.append(_builtin(words))
                words = []
            if token.startswith("["):
                size = token[1:-1].strip()
                try:
                    size = str(int(size.rstrip("uUlL"), 0))
                except ValueError:
                    size = "?" if size else ""
                token = f"[{size}]"
            if token:
                parts.append(token)
        out = " ".join(parts)
        out = re.sub(r"\s*([*&,()\[\]])\s*", r"\1", out)
        self.memo[kind] = out
        return out

    def _expand(self, word: str, text: str, start: int, end: int) -> str:
        target = self.typedefs.get(word)
        if target is None or target == word:
            return word
        if re.search(r"[\[(*&]", target):
            # an array, function or pointer type only stands alone (or after const): Mtx, const Mtx
            alone = re.fullmatch(r"\s*(?:(?:const|volatile)\s+)*", text[:start]) and not text[end:].strip()
            return target if alone else word
        return target

    def param(self, kind: str) -> str:
        """A parameter's type as the function's type has it: arrays and functions become pointers, a top-level
        const or volatile is dropped."""
        out = self.canon(kind)
        array = re.match(r"([^\[]*?)\[[^\]]*\](.*)$", out)
        if array and "(" not in array[1]:
            out = f"{array[1]}*" if not array[2] else f"{array[1]}(*){array[2]}"
        if not re.search(r"[*&\[(]", out):
            out = re.sub(r"\b(?:const|volatile)\s*", "", out).strip()
        out = re.sub(r"\*(?:const|volatile)$", "*", out)
        return out

    def value(self, kind: str) -> str:
        return self.param(kind) if not re.search(r"[*&\[(]", self.canon(kind)) else self.canon(kind)


def _known(kind: str) -> bool:
    """A type reads as one: no two names side by side (a macro word left in front of it, OBJECT_NAMES u32)."""
    return not re.search(r"(?<![\w])(?!(?:const|volatile|unsigned|signed|short|long|int|char|float|double|void|bool)"
                         r"\b)[A-Za-z_]\w* (?!(?:const|volatile)\b)[A-Za-z_]\w*", kind) \
        or bool(re.fullmatch(r"[\w ]*", kind) and all(w in _BUILTIN for w in kind.split()))


def _same_array(a: str, b: str) -> bool:
    """A variable's types agree; a dimension left out or named by a constant matches any size."""
    if a == b:
        return True
    if re.sub(r"\[[^\]]*\]", "[]", a) != re.sub(r"\[[^\]]*\]", "[]", b):
        return False
    return all(x == y or x in ("", "?") or y in ("", "?")
               for x, y in zip(re.findall(r"\[([^\]]*)\]", a), re.findall(r"\[([^\]]*)\]", b)))


def typing_relations(facts: dict[str, dict], counted: Container[str]) -> dict[str, list[Finding]]:
    """decl_mismatch and fn_cast by file, for the files in counted (facts: typing_facts() of every
    file of the revision, library files included)."""
    out = collections.defaultdict(list)
    types = _Types(pair for f in facts.values() for pair in f["typedefs"])

    # fn_cast: a cast to a function type, unless what it casts is a function of that type already
    def signature(ret: str, params: tuple[str, ...]) -> tuple[str, tuple[str, ...]]:
        return types.value(ret), tuple(types.param(p) for p in params)

    fn_types = collections.defaultdict(set)   # typedef name -> its signatures, over the tree
    local_types = {}                          # (file, typedef name) -> the signature it has there
    for rel, f in facts.items():
        for name, ret, params in f["fn_types"]:
            fn_types[name].add(signature(ret, params))
            local_types[(rel, name)] = signature(ret, params)
    free, free_defined = collections.defaultdict(set), collections.defaultdict(set)
    for rel, f in facts.items():
        for name, is_def, _, ret, params, *_ in f["functions"]:
            (free_defined if is_def else free)[name].add(signature(ret, params))
    for name, defined in free_defined.items():
        free[name] = defined   # what the function is, whatever a prototype says
    members = collections.defaultdict(set)
    for rel, f in facts.items():
        for owner, name, ret, params in f["members"]:
            members[(owner, name)].add(signature(ret, params))

    def real(operand: str) -> tuple | None:
        """The one signature of the function `operand` names, else None."""
        parts = operand.split("::")
        found = members.get((parts[-2], parts[-1])) if len(parts) > 1 else free.get(operand)
        return next(iter(found)) if found and len(found) == 1 else None

    def same(targets: set, operand: str) -> bool:
        return real(operand) in targets

    def target_types(rel: str, name: str) -> set:
        return {local_types[(rel, name)]} if (rel, name) in local_types else fn_types[name]

    # A type-erased table: an array whose initializer stores in each element one function cast to one slot
    # typedef, the functions having two or more signatures. Such a cast is how the table is written when the tree
    # casts back from that array to the function's own signature, and the cast back is the other half of it. A
    # function of a signature nothing casts back to, a cast back to a signature nothing stored has, a second cast
    # in an element, or a cast of anything but a function name, still counts.
    backs = collections.defaultdict(set)   # array name -> the function signatures cast to from it
    for rel, f in facts.items():
        for name, _, _, operand, element in f["casts"]:
            if name in fn_types and not element and operand:
                backs[operand.split("::")[-1]] |= target_types(rel, name)
    erased = set()   # (file, element) of the casts that store a function in a type-erased table
    stored_kinds = collections.defaultdict(set)   # array name -> the signatures stored in it type-erased
    for rel, f in facts.items():
        elements = collections.defaultdict(list)
        for name, _, _, operand, element in f["casts"]:
            if name in fn_types and element:
                elements[element].append((name, real(operand)))
        tables = collections.defaultdict(list)
        for element, stored in elements.items():
            if len(stored) == 1 and stored[0][1] and stored[0][1] not in target_types(rel, stored[0][0]):
                tables[element[:2]].append((element, *stored[0]))
        for (array, _), stored in tables.items():
            kinds = {kind for _, _, kind in stored}
            if len({name for _, name, _ in stored}) == 1 and len(kinds) >= 2:
                stored_kinds[array] |= kinds & backs[array]
                if rel in counted:
                    erased |= {(rel, element) for element, _, kind in stored if kind in backs[array]}

    for rel, f in facts.items():
        if rel not in counted:
            continue
        for name, text, line, operand, element in f["casts"]:
            if name in fn_types and not same(target_types(rel, name), operand) and (rel, element) not in erased:
                if not element and operand and target_types(rel, name) & stored_kinds[operand.split("::")[-1]]:
                    continue   # the cast back from a type-erased table to a signature stored in it
                out[rel].append(Finding("fn_cast", text, line))
        for text, line, kind, operand in f["spelled"]:
            if not kind or not same({signature(*kind)}, operand):
                out[rel].append(Finding("fn_cast", text, line))

    # call_cast: a cast of a function's result to the type it returns, or to that type with const added or dropped.
    # Every declaration of the name must give it that one return type (pow may be the C library's or a unit's own).
    def unconst(kind: str) -> str:
        return re.sub(r"\bconst\s*", "", kind)

    returns = collections.defaultdict(set)
    for rel, f in facts.items():
        for name, _, _, ret, *_ in f["functions"] + f["block_functions"]:
            returns[name].add(types.value(ret))
        for owner, name, ret, _ in f["members"]:
            returns[f"{owner}::{name}"].add(types.value(ret))
    for rel, f in facts.items():
        if rel not in counted:
            continue
        for cast, name, line in f["call_casts"]:
            found = returns.get(name if "::" not in name else "::".join(name.split("::")[-2:]))
            if not found or len(found) != 1:
                continue
            kind, ret = types.value(cast), next(iter(found))
            if kind == ret or kind.endswith("*") and ret.endswith("*") and unconst(kind) == unconst(ret):
                out[rel].append(Finding("call_cast", f"({cast}){name}(...)", line))

    # decl_mismatch
    functions = collections.defaultdict(list)
    for rel, f in facts.items():
        for name, is_def, static, ret, params, line, cond, empty, c_file in f["functions"] + f["block_functions"]:
            functions[name].append((rel, is_def, static, ret, params, line, cond, empty, c_file))
    standard = {name for rel, f in facts.items() if Path(rel).name in _STANDARD_HEADERS
                for name, *_ in f["functions"]}
    for name, places in functions.items():
        if name in standard:
            continue
        shared = [p for p in places if p[1] and not p[2]]
        for rel, is_def, static, ret, params, line, cond, empty, c_file in places:
            if is_def or rel not in counted:
                continue
            own = [p for p in places if p[0] == rel and p[1] and p[2]]
            if own or static:
                defs = own
            else:
                defs = shared
            defs = [d for d in defs if _compatible(cond, d[6])]
            if len(defs) != 1:
                continue
            drel, _, _, dret, dparams, _, _, dempty, dc_file = defs[0]
            why = []
            if ret and dret and _known(types.value(ret)) and _known(types.value(dret)) \
                    and types.value(ret) != types.value(dret):
                why.append(f"returns {ret}, defined {dret}")
            if (empty or dempty) and (c_file or dc_file):
                pass   # C: () declares no parameter types
            elif len(params) != len(dparams):
                why.append(f"{len(params)} parameters, defined {len(dparams)}")
            else:
                why += [f"parameter {i + 1} {a}, defined {b}" for i, (a, b) in enumerate(zip(params, dparams))
                        if types.param(a) != types.param(b) and _known(types.param(a)) and _known(types.param(b))]
            if why:
                where = "this file" if drel == rel else Path(drel).name
                out[rel].append(Finding("decl_mismatch", f"{name}: {'; '.join(why)} (defined in {where})", line))
    variables = collections.defaultdict(list)
    for rel, f in facts.items():
        for name, is_def, static, kind, line, cond in f["variables"]:
            variables[name].append((rel, is_def, static, kind, line, cond))
    for name, places in variables.items():
        shared = [p for p in places if p[1] and not p[2] and Path(p[0]).suffix.lower() not in HEADER_SUFFIXES]
        for rel, is_def, static, kind, line, cond in places:
            if is_def or rel not in counted:
                continue
            defs = [d for d in shared if _compatible(cond, d[5])]
            if len(defs) != 1:
                continue
            drel, _, _, dkind, _, _ = defs[0]
            a, b = types.canon(kind), types.canon(dkind)
            if _known(a) and _known(b) and not _same_array(a, b):
                where = "this file" if drel == rel else Path(drel).name
                out[rel].append(Finding("decl_mismatch", f"{name}: declared {kind}, defined {dkind} "
                                                         f"(defined in {where})", line))

    return dict(out)


# --- per-file scan ----------------------------------------------------------------------------------------------

Hunk = tuple[range, range]   # a diff hunk: the lines base removed, the lines head added


@dataclass
class Finding:
    key: str
    text: str
    line: int
    context: str = ""   # the source line, set when two revisions are compared (identity())


_CAST_TYPE = r"\(\s*(?:const\s+)?([A-Za-z_]\w*)\s*\*\s*\)\s*"
_MEMBER_AFTER = re.compile(r"\s*\)\s*->")   # ((T *)this)->
_THIS_CAST = re.compile(_CAST_TYPE + r"(?:\(\s*this\s*\)|this\b(?!\s*(?:->|\.|\[)))"
                        r"|\b(?:static|reinterpret)_cast\s*<\s*(?:const\s+)?([A-Za-z_]\w*)\s*\*\s*>\s*\(\s*this\s*\)")
_BYTE_THIS = (r"\(\s*\(?\s*(?:const\s+)?(?:u8|s8|char|unsigned\s+char|signed\s+char)\s*\*\s*\)\s*\(?\s*this\s*\)?"
              r"\s*\+\s*(0x[0-9A-Fa-f]+|\d+)\s*\)?")
_SUB_CALLS = (
    ("flat", re.compile(r"\b([A-Z][A-Za-z0-9]*[a-z0-9])__[a-z_]\w*\s*\(\s*" + _BYTE_THIS)),
    ("mangled", re.compile(r"\b[A-Za-z_~]\w*?__(\d+)([A-Za-z_]\w*?)F\w*\s*\(\s*" + _BYTE_THIS)),
    ("cast", re.compile(r"\(\s*\(\s*([A-Za-z_]\w*)\s*\*\s*\)\s*" + _BYTE_THIS + r"\s*\)\s*->\s*~?\w+\s*\(")),
)
_CLASS_DECL = re.compile(r"\b(?:class|struct|union)\s+([A-Za-z_]\w*)\s*(?:final\s*)?(?::(?!:)\s*([^{;]*))?\{")
_TYPEDEF = re.compile(r"\btypedef\s+(?:(?:struct|class|union)\s+)?([A-Za-z_]\w*)\s+([A-Za-z_]\w*)\s*;")
_TYPEDEF_BODY = re.compile(r"\btypedef\s+(?:struct|class|union)\s*\w*\s*\{")
_USING = re.compile(r"\busing\s+([A-Za-z_]\w*)\s*=\s*(?:(?:struct|class|union)\s+)?([A-Za-z_]\w*)\s*;")


@dataclass
class FileScan:
    counts: collections.Counter                 # catalog key -> count (zkit's method)
    this_casts: list[tuple[str, str, int]]      # (owner class, cast type, line)
    subobject_calls: list[tuple[str, int]]      # (call text, line)
    classes: dict[str, set[str]]                # class declared here -> its direct bases
    aliases: dict[str, str]                     # typedef / using name -> the type it names
    bodies: dict[str, int]                      # class with a body here, not nested in another -> its line
    found: list[Finding] | None = None          # every catalog finding with its line, kept for changed files only
    c_functions: list[tuple[int, str]] = dataclasses.field(default_factory=list)   # header: (line, extern "C" fn)
    signatures: list = dataclasses.field(default_factory=list)   # see signatures()
    overlays: list = dataclasses.field(default_factory=list)     # see plain_structs()
    blobs: dict = dataclasses.field(default_factory=dict)        # struct of byte arrays declared here -> its size
    var_casts: list = dataclasses.field(default_factory=list)    # (declared class, cast class, cast text, line)
    void_uses: list = dataclasses.field(default_factory=list)    # see void_function_candidates()
    void_fields: set = dataclasses.field(default_factory=set)    # fields declared void * (member_types())
    typed_fields: set = dataclasses.field(default_factory=set)   # fields declared with another type
    prototypes: list = dataclasses.field(default_factory=list)   # header: see free_prototypes()
    c_definitions: list = dataclasses.field(default_factory=list)   # C++ source: see extern_c_defined()
    typing: dict = dataclasses.field(default_factory=dict)          # see typing_facts()
    this_members: list = dataclasses.field(default_factory=list)    # (owner, cast type, line): ((T *)this)->x
    members: tuple = ((), frozenset())   # member_facts(): (declared members, defined (class, name) pairs)
    layouts: list = dataclasses.field(default_factory=list)        # see record_layouts()
    object_casts: list = dataclasses.field(default_factory=list)   # see object_casts()
    type_aliases: list = dataclasses.field(default_factory=list)   # (type, typedef or using name, line)


class _Blanked:
    """blank(text), its function definitions and class bodies, each computed once and only when a check needs it."""

    def __init__(self, text: str):
        self.text, self.code, self._defs, self._bodies, self._line = text, None, None, None, None
        self._prototypes: list[Definition] = []
        self._kept, self._matches = None, None
        self._typed: dict | None = None

    def __call__(self) -> str:
        if self.code is None:
            self.code = blank(self.text)
        return self.code

    def kept(self) -> str:
        """blank_comments(text): code and preprocessor lines kept, comments and literals blanked."""
        if self._kept is None:
            self._kept = blank_comments(self.text)
        return self._kept

    def matches(self, pattern: Pattern) -> list[re.Match]:
        """A catalog pattern's matches on kept(), found once (address_ident reads the address-named checks')."""
        if self._matches is None:
            self._matches = {}
        if pattern.key not in self._matches:
            kept = self.kept()
            self._matches[pattern.key] = [] if pattern.needle and not pattern.needle.search(kept) else \
                list(pattern.regex.finditer(kept))
        return self._matches[pattern.key]

    def defs(self) -> list[Definition]:
        if self._defs is None:
            self._defs = definitions(self(), self._prototypes)
        return self._defs

    def prototypes(self) -> list[Definition]:
        self.defs()
        return self._prototypes

    def bodies(self) -> list[tuple[int, str, str]]:
        if self._bodies is None:
            self._bodies = class_bodies(self()) if _HAS_CLASS.search(self.text) else []
        return self._bodies

    def line(self, offset: int) -> int:
        if self._line is None:
            self._line = _line_index(self())
        return self._line(offset)


_HAS_CLASS = re.compile(r"\b(?:class|struct|union)\b")

# The C standard <math.h> functions (C99 7.12, with their f and l forms) and MSL's float classification helpers.
# A copy of one of their library bodies reads a float's bits through an integer pointer, as the library does.
_MATH_LIBRARY = re.compile(
    r"__fpclassify[fdl]?|__signbit[fdl]?"
    r"|(?:a?(?:cos|sin|tan)h?|atan2|exp2?|expm1|frexp|ilogb|ldexp|log(?:10|1p|2|b)?|modf|scalbl?n|cbrt|fabs"
    r"|hypot|pow|sqrt|erfc?|[lt]gamma|ceil|floor|nearbyint|l{0,2}rint|l{0,2}round|trunc|fmod|remainder|remquo"
    r"|copysign|nan|nextafter|nexttoward|fdim|fmax|fmin|fma)[fl]?")


def _math_library_lines(blanked: _Blanked) -> list[tuple[int, int]]:
    """The first and last line of each free function defined here under a <math.h> or MSL helper name."""
    return [(blanked.line(d.open), blanked.line(d.end)) for d in blanked.defs()
            if not d.scope and not d.in_class and _MATH_LIBRARY.fullmatch(d.name)]


# A libc text parser's first argument: `atoi((char *)line + 8)` reads the number after the matched "CONNECT " prefix.
# The cast is the sign conversion from a u8 text buffer and the offset counts characters, not a field's bytes.
_TEXT_PARSER_CALL = re.compile(r"\b(?:ato(?:i|ll?|f)|strto(?:u?ll?|[df]|ld)|sscanf)\s*\(\s*$")
_CHAR_TEXT_OFFSET = re.compile(r"\(\s*(?:const\s+)?char\s*\*\s*\)\s*[\w.\->]+\s*\+\s*\d+")


def _text_parser_arg(kept: str, match: re.Match) -> bool:
    """A raw_offset match that is `(char *)text + n`, n decimal, passed whole as a libc parser's first argument."""
    if not _CHAR_TEXT_OFFSET.fullmatch(match[0]) or kept[match.end():].lstrip()[:1] not in (",", ")"):
        return False
    return bool(_TEXT_PARSER_CALL.search(kept, max(0, match.start() - 40), match.start()))


def catalog_findings(rel: str, text: str, blanked: _Blanked | None = None) -> list[Finding]:
    """Every catalog finding of a file, with its 1-based line."""
    header = Path(rel).suffix.lower() in HEADER_SUFFIXES
    blanked = blanked or _Blanked(text)
    kept = blanked.kept()
    line = None
    out = []
    for pattern in CATALOG:
        if header and pattern.sources_only:
            continue
        if pattern.key in PARSED:
            kept_lines = _kept_lines(pattern.key, rel)
            parsed = PARSED[pattern.key](rel, text, blanked)
            out += [Finding(pattern.key, found, where) for where, found in parsed if where not in kept_lines]
            out += [Finding("stale_kept", f"KEPT_FORMS {pattern.key} line {where}", where)
                    for where in sorted(kept_lines - {where for where, _ in parsed})]
            continue
        if pattern.key in TREE_CHECKS:
            continue
        matches = blanked.matches(pattern)
        library = _math_library_lines(blanked) if pattern.key == "punned_deref" and matches else []
        for match in matches:
            if pattern.key == "raw_offset" and _text_parser_arg(kept, match):
                continue
            line = line or _line_index(kept)
            at = line(match.start())
            if not any(first <= at <= last for first, last in library):
                out.append(Finding(pattern.key, match[0][:80], at))
    return out


def scan_file(rel: str, text: str, keep: bool = False) -> FileScan:
    header = Path(rel).suffix.lower() in HEADER_SUFFIXES
    blanked = _Blanked(text)
    found = catalog_findings(rel, text, blanked)
    counts = collections.Counter(f.key for f in found)
    code = blanked.code

    this_casts, subobject_calls, this_members = [], [], []
    classes: dict[str, set[str]] = collections.defaultdict(set)
    aliases: dict[str, str] = {}
    type_aliases = []
    if any(word in text for word in ("class", "struct", "union", "typedef", "using")):
        code = blanked()
        for match in _CLASS_DECL.finditer(code):
            bases = classes[match[1]]
            for base in (match[2] or "").split(","):
                base = re.sub(r"<.*", "", re.sub(r"\b(?:public|private|protected|virtual)\b", "", base))
                base = base.split("::")[-1].strip()
                if base:
                    bases.add(base)
        for match in _TYPEDEF.finditer(code):
            aliases[match[2]] = match[1]
            type_aliases.append((match[1], match[2], match.start()))
        for match in _USING.finditer(code):
            aliases[match[1]] = match[2]
            type_aliases.append((match[2], match[1], match.start()))
        for match in _TYPEDEF_BODY.finditer(code):
            close = _matching(code, match.end() - 1)
            name = re.match(r"\s*([A-Za-z_]\w*)\s*;", code[close + 1:close + 200])
            if name:
                classes.setdefault(name[1], set())
    if "this" in text and (not header or "{" in text):
        code = blanked()
        if _THIS_CAST.search(code) or re.search(_BYTE_THIS, code):
            line = _line_index(code)
            for definition in blanked.defs():
                owner = definition.owner
                if owner is None:
                    continue
                body = code[definition.open:definition.end]
                for match in _THIS_CAST.finditer(body):
                    this_casts.append((owner, match[1] or match[2], line(definition.open + match.start())))
                    if _MEMBER_AFTER.match(body, match.end()) and body[:match.start()].rstrip().endswith("("):
                        this_members.append(this_casts[-1])
                for kind, regex in _SUB_CALLS:
                    for match in regex.finditer(body):
                        target = match[2][:int(match[1])] if kind == "mangled" else match[1]
                        offset = int(match[3] if kind == "mangled" else match[2], 0)
                        if target == owner and offset:
                            call = " ".join(match[0].split())
                            subobject_calls.append((f"{owner}: {call}", line(definition.open + match.start())))
    bodies = {}
    for offset, _, name in blanked.bodies():
        bodies.setdefault(name, blanked.line(offset))
    c_functions = extern_c_functions(text, blanked()) if header and "extern" in text else []
    var_casts = [(c.declared, c.cast, c.text, blanked.line(c.offset)) for c in typed_casts(blanked)
                 if c.depth == 1 and c.declared_depth == 1 and not c.address and not c.member and c.name != "this"
                 and c.declared and c.declared != c.cast] if "*)" in text or "_cast" in text else []
    suffix = Path(rel).suffix.lower()
    void_fields, typed_fields = member_types(blanked)
    type_aliases = [(target, alias, blanked.line(at)) for target, alias, at in type_aliases if target != alias]
    return FileScan(counts, this_casts, subobject_calls, dict(classes), aliases, bodies,
                    found if keep else None, c_functions, signatures(blanked), *plain_structs(blanked),
                    var_casts=var_casts, void_uses=void_function_candidates(text, blanked),
                    void_fields=void_fields, typed_fields=typed_fields,
                    prototypes=free_prototypes(blanked) if header else [],
                    c_definitions=extern_c_defined(text, blanked) if suffix in CPP_SUFFIXES and "extern" in text
                    else [], typing=typing_facts(rel, blanked), this_members=this_members,
                    members=member_facts(blanked), layouts=record_layouts(blanked) if blanked.bodies() else [],
                    object_casts=object_casts(blanked) if "*)" in text or "_cast" in text else [],
                    type_aliases=type_aliases)


class ClassMap:
    """Declared classes and their bases, merged over every file (a class declared twice keeps every base)."""

    def __init__(self, scans: Iterable[FileScan]):
        self.bases: dict[str, set[str]] = collections.defaultdict(set)
        self.aliases: dict[str, str] = {}
        for scan in scans:
            for name, bases in scan.classes.items():
                self.bases[name].update(bases)
            self.aliases.update(scan.aliases)
        self._ancestors: dict[str, set[str]] = {}

    def resolve(self, name: str) -> str:
        seen = set()
        while name in self.aliases and name not in seen:
            seen.add(name)
            name = self.aliases[name]
        return name

    def ancestors(self, name: str) -> set[str]:
        if name not in self._ancestors:
            out, todo = set(), [name]
            while todo:
                for base in self.bases.get(todo.pop(), ()):
                    base = self.resolve(base)
                    if base not in out:
                        out.add(base)
                        todo.append(base)
            self._ancestors[name] = out
        return self._ancestors[name]

    def unrelated(self, owner: str, target: str) -> bool:
        """True only when both are declared classes and neither derives from the other."""
        owner, target = self.resolve(owner), self.resolve(target)
        if owner not in self.bases or target not in self.bases or owner == target:
            return False
        return target not in self.ancestors(owner) and owner not in self.ancestors(target)


def ownership(scan: FileScan, classes: ClassMap) -> list[Finding]:
    out = [Finding("this_cast", f"{owner}: ({target} *)this", line)
           for owner, target, line in scan.this_casts if classes.unrelated(owner, target)]
    out += [Finding("subobject_call", text[:120], line) for text, line in scan.subobject_calls]
    return out


def base_this_casts(scan: FileScan, classes: ClassMap) -> list[Finding]:
    """`((Base *)this)->member` in a member function of a class that derives from Base: the member is in scope as
    it is (or as Base::member when the class hides it), so the cast only repeats what the class declares."""
    return [Finding("base_this_cast", f"{owner}: (({target} *)this)->", line)
            for owner, target, line in scan.this_members
            if classes.resolve(target) != classes.resolve(owner)
            and classes.resolve(target) in classes.ancestors(classes.resolve(owner))]


def _member_symbols(pairs: Iterable[tuple[str, str]]) -> set[tuple[str, str]]:
    """(class, name) of every member symbol in the symbols.txt texts: CW's name__<length><class>... and
    name__Q<n>_<length><outer><length><class>... (the innermost class)."""
    out = set()
    for symbols_text, _ in pairs:
        for line in symbols_text.splitlines():
            symbol = line.split("=", 1)[0].strip()
            at = symbol.find("__", 1)
            while at > 0 and not re.match(r"\d|Q\d_", symbol[at + 2:at + 4]):
                at = symbol.find("__", at + 1)
            if at <= 0:
                continue
            rest, count = symbol[at + 2:], 1
            if rest.startswith("Q"):
                count, rest = int(rest[1]), rest[3:]
            owner = None
            for _ in range(count):
                length = re.match(r"\d+", rest)
                if not length:
                    owner = None
                    break
                size = int(length[0])
                owner, rest = rest[length.end():length.end() + size], rest[length.end() + size:]
            if owner:
                out.add((owner, symbol[:at]))
    return out


def undefined_members(scans: dict[str, FileScan], config: "Config") -> dict[str, list[Finding]]:
    """Member functions and static data members a class declares that nothing defines: no file has a body for
    Class::name (in the class or out of it) or names it, and no symbols.txt has a symbol for it. The declaration
    describes a function or variable the game does not have."""
    defined = set().union(*(scan.members[1] for scan in scans.values()), _member_symbols(config.pairs))
    out = collections.defaultdict(list)
    for rel, scan in scans.items():
        for owner, name, static, line in scan.members[0]:
            if (owner, name) not in defined:
                out[rel].append(Finding("undefined_member", f"{'static ' if static else ''}{owner}::{name}", line))
    return out


def duplicates(scans: dict[str, FileScan]) -> dict[str, list[Finding]]:
    """Classes with a body in more than one file: every copy after the first, a header's copy coming first.
    A name declared only in .c files is left out, since separate C files may each keep their own struct."""
    homes = collections.defaultdict(list)
    for rel, scan in scans.items():
        for name, line in scan.bodies.items():
            homes[name].append((rel, line))
    out = collections.defaultdict(list)
    for name, places in homes.items():
        if len(places) < 2 or all(Path(rel).suffix.lower() == ".c" for rel, _ in places):
            continue
        places.sort(key=lambda place: (Path(place[0]).suffix.lower() not in HEADER_SUFFIXES, place[0]))
        for rel, line in places[1:]:
            out[rel].append(Finding("duplicate_class", name, line))
    return out


_PAD_FIRST = re.compile(r"\s*(?:(?:unsigned|signed|const|volatile)\s+)*[A-Za-z_]\w*\s+"
                        r"(?:pad|unk|padding|gap|reserved|_)\w*\s*\[")
_BYTE_ARRAY = re.compile(r"\s*(?:const\s+)?(?:u8|s8|char|(?:un)?signed\s+char|u?int8_t)\s+\w+\s*((?:\[[^\]]+\]\s*)+)$")


def plain_structs(blanked: _Blanked) -> tuple[list[tuple[str, int, str]], dict[str, int]]:
    """Class bodies of plain fields (no member functions or nested bodies). Overlays: (name, line, `struct Name`) of
    those that start with padding or are a single array, the shapes of a view over part of something else and of a
    blob for copying bytes. Blobs: name -> size of those made only of byte arrays with literal sizes."""
    out, blobs = [], {}
    code = blanked()
    for offset, keyword, name in blanked.bodies():
        brace = code.index("{", offset)
        inner = re.sub(r"\b(?:public|private|protected)\s*:(?!:)", "", code[brace + 1:_matching(code, brace)])
        if re.search(r"[(){]", inner):
            continue
        fields = [field for field in inner.split(";") if field.strip()]
        if len(fields) == 1 and fields[0].rstrip().endswith("]") or len(fields) > 1 and _PAD_FIRST.match(fields[0]):
            out.append((name, blanked.line(offset), f"{keyword} {name}"))
        arrays = [_BYTE_ARRAY.match(field) for field in fields]
        if fields and all(arrays):
            try:
                blobs[name] = sum(math.prod(int(n, 0) for n in re.findall(r"\[\s*(\w+)\s*\]", a[1])) for a in arrays)
            except ValueError:
                pass
    return out, blobs


# --- one type per thing: two record types with the same fields ------------------------------------------------------
# A record's layout is its bases and its fields' types in order, with an integer's spelling and signedness left out
# (u32, unsigned long and s32 are one 32-bit field). A class with a virtual, a destructor or a member function it
# only declares (defined out of line, not weak) has none: CW does no code folding, so two such bodies are two types.

_FIELD_WIDTH = {"u8": "i8", "s8": "i8", "char": "i8", "unsigned char": "i8", "signed char": "i8", "uint8_t": "i8",
                "int8_t": "i8", "u16": "i16", "s16": "i16", "short": "i16", "signed short": "i16",
                "unsigned short": "i16", "uint16_t": "i16", "int16_t": "i16", "u32": "i32", "s32": "i32",
                "int": "i32", "signed": "i32", "signed int": "i32", "long": "i32", "signed long": "i32",
                "unsigned": "i32", "unsigned int": "i32", "unsigned long": "i32", "uint32_t": "i32", "int32_t": "i32",
                "float": "f32", "double": "f64"}
_FIELD_TYPE = re.compile(r"((?:(?:unsigned|signed|long|short)\s+)*[A-Za-z_][\w:]*(?:\s*<[^<>;]*>)?)\s*(.*)", re.S)
_DECLARATOR = re.compile(r"(\**)\s*([A-Za-z_]\w*)\s*((?:\[[^\]]*\]\s*)*)(?::\s*(\w+))?")
_FN_FIELD = re.compile(r"[^(]*\(\s*\*\s*[A-Za-z_]\w*\s*\)\s*\(")
LOCAL_COPY_FIELDS = 5   # a source file's own record copies a header's by chance below this many fields


def _layout(code: str, brace: int) -> tuple | None:
    """The field types of the class body at brace, in order, or None when it is not a plain record."""
    inner = code[brace + 1:_matching(code, brace)]
    if re.search(r"\bvirtual\b|~", inner):
        return None
    statements, flat, depth = [], [], 0
    for c in inner:
        if c == "{":
            if depth == 0:
                statements.append(("".join(flat), True))
                flat = []
            depth += 1
        elif c == "}":
            depth -= 1
        elif depth == 0 and c == ";":
            statements.append(("".join(flat), False))
            flat = []
        elif depth == 0:
            flat.append(c)
    fields = []
    for text, opens in statements:
        text = re.sub(r"\b(?:public|private|protected)\s*:(?!:)", "", text).strip()
        if not text:
            continue
        if opens:   # an inline member's body (weak), or a nested record whose fields are not read here
            if re.search(r"\)\s*(?:const\s*)?$", text):
                continue
            return None
        if re.match(r"(?:static|typedef|friend|using|enum|template)\b", text):
            continue
        text = re.sub(r"\b(?:const|volatile|mutable|struct|class|union|enum)\b\s*", "", text).strip()
        if "(" in text:
            if _FN_FIELD.match(text):
                fields.append(("fn*", ""))
                continue
            return None   # a member function defined out of line
        match = _FIELD_TYPE.fullmatch(text)
        if not match:
            return None
        kind = " ".join(match[1].split())
        kind = _FIELD_WIDTH.get(kind, kind)
        for part in match[2].split(","):
            declarator = _DECLARATOR.fullmatch(part.strip())
            if not declarator:
                return None
            fields.append((kind + declarator[1], re.sub(r"\s", "", declarator[3])
                           + (":" + declarator[4] if declarator[4] else "")))
    return tuple(fields)


def record_layouts(blanked: _Blanked) -> list[tuple[str, int, tuple]]:
    """(name, line, layout) of each plain record with a body here (two fields or more): its bases and _layout()."""
    code, out = blanked(), []
    for offset, _, name in blanked.bodies():
        brace = code.index("{", offset)
        fields = _layout(code, brace)
        if fields is None or len(fields) < 2:
            continue
        base = re.search(r":(?!:)\s*([^{]*)$", code[offset:brace])
        bases = tuple(sorted(re.sub(r"\b(?:public|private|protected|virtual)\b", "", b).strip()
                             for b in base[1].split(","))) if base else ()
        out.append((name, blanked.line(offset), (bases, fields)))
    return out


def object_casts(blanked: _Blanked) -> list[tuple[str, str, int]]:
    """(declared type, cast type, line) of each cast of an object's address, or of a pointer to it, to a pointer to
    another class: `(RadarDot *)&radar_marker_buffer` with `RadarMarker radar_marker_buffer[128];`."""
    out = []
    for c in typed_casts(blanked):
        if c.depth != 1 or c.member or c.name == "this" or not c.declared:
            continue
        declared = re.sub(r"^(?:(?:const|volatile|struct|class|union)\s+)+", "", c.declared)
        if declared != c.cast and (c.declared_depth == 0 if c.address else c.declared_depth == 1 or c.array):
            out.append((declared, c.cast, blanked.line(c.offset)))
    return out


def _component(rel: str) -> str:
    """The library a file belongs to: middleware/<folder>, or the game."""
    parts = rel.split("/")
    return "/".join(parts[:2]) if parts[0] == "middleware" else "game"


def duplicate_types(scans: dict[str, FileScan]) -> dict[str, list[Finding]]:
    """duplicate_type findings by file: two records of one library with the same layout (record_layouts()) where a
    cast hands an object of one to code reading it as the other ("cast / declared", at the first such cast in a
    file), a game typedef names a game record again ("alias / record", at the typedef), or a source file keeps its
    own record of LOCAL_COPY_FIELDS fields or more that a header of its library declares ("copy / header's", at the
    copy). A game type and an SDK or middleware type with the same fields are two libraries' types; two G_* packets
    are two commands."""
    places, defined = collections.defaultdict(set), collections.defaultdict(set)   # name -> {(library, layout)}
    for rel, scan in scans.items():
        for name, _, layout in scan.layouts:
            places[name].add((_component(rel), layout))
        for name in scan.bodies:
            defined[name].add(_component(rel))
    same = lambda a, b: bool(places.get(a, set()) & places.get(b, set())) and not (a[:2] == b[:2] == "G_")
    out = collections.defaultdict(list)
    for rel, scan in scans.items():
        found = set()
        for declared, cast, line in scan.object_casts:
            if same(declared, cast) and (cast, declared) not in found:
                found.add((cast, declared))
                out[rel].append(Finding("duplicate_type", f"{cast} / {declared}", line))
        if rel.startswith(GAME_ROOTS):
            out[rel] += [Finding("duplicate_type", f"{alias} / {target}", line)
                         for target, alias, line in scan.type_aliases
                         if "game" in defined.get(target, ()) and alias not in defined
                         and not (alias[:2] == target[:2] == "G_")]
    headers = collections.defaultdict(list)   # (library, layout) -> names a header declares with it
    for rel, scan in scans.items():
        if Path(rel).suffix.lower() in HEADER_SUFFIXES:
            for name, _, layout in scan.layouts:
                headers[(_component(rel), layout)].append(name)
    for rel, scan in scans.items():
        if Path(rel).suffix.lower() not in HEADER_SUFFIXES:
            for name, line, layout in scan.layouts:
                kept = sorted(n for n in headers.get((_component(rel), layout), ()) if n != name)
                if kept and len(layout[1]) >= LOCAL_COPY_FIELDS and not (name[:2] == kept[0][:2] == "G_"):
                    out[rel].append(Finding("duplicate_type", f"{name} / {kept[0]}", line))
    return {rel: found for rel, found in out.items() if found}


_BLOB_SIZE = re.compile(r"ByteBlock_?(?:0x)?([0-9A-Fa-f]{1,4})")


def renamed_blobs(before: Iterable[FileScan], after: dict[str, FileScan],
                  texts: dict[str, str]) -> dict[str, list[Finding]]:
    """blob_type findings at each mention of a struct of byte arrays a change added in place of a size-named blob it
    removed: `struct ByteBlock_78 { u8 bytes[0x78]; };` renamed `struct BodyCopy { u8 data[0x78]; };` is still a
    blob. Only a change shows the rename, so these count in comparisons only."""
    sizes = lambda scans: {int(size[1], 16) for scan in scans for f in scan.found
                           if f.key == "blob_type" and (size := _BLOB_SIZE.search(f.text))}
    gone = sizes(before) - sizes(after[rel] for rel in texts)
    old = {name for scan in before for name in scan.bodies}
    names = {name for rel in texts for name, size in after[rel].blobs.items() if size in gone and name not in old}
    if not names:
        return {}
    mention = re.compile(r"\b(?:" + "|".join(map(re.escape, sorted(names))) + r")\b")
    out = {}
    for rel, text in texts.items():
        if mention.search(text):
            code = blank(text)
            line = _line_index(code)
            out[rel] = [Finding("blob_type", m[0], line(m.start())) for m in mention.finditer(code)]
    return out


_TAG = r"(?:(?:const|volatile|struct|class|union)\s+)*"


def _type_use(code: str, start: int, end: int, name: str) -> str:
    """How one mention of a class name uses it: "declaration" (its body, a forward declaration, a typedef), "size",
    "cast" (a pointer cast to it, or a local holding one), or "typed" (anything else: a variable, member, parameter
    or return type, a base, a scope)."""
    before, after = code[max(0, start - 80):start], code[end:end + 160]
    if (re.search(r"\b(?:class|struct|union)\s*$", before) and re.match(r"\s*(?:final\s*)?[:{;]", after)
            or re.search(r"}\s*$", before) and re.match(r"\s*[;,]", after)
            or re.search(r"\btypedef\s+(?:struct|class|union)\s+(?:\w+\s*)?$", before) and re.match(r"\s*\w*\s*;", after)):
        return "declaration"
    if re.search(r"\b(?:sizeof|alignof)\s*\(\s*" + _TAG + "$", before):
        return "size"
    if (re.search(r"\(\s*" + _TAG + "$", before) and re.match(r"\s*\*+\s*(?:const\s*)?\)", after)
            or re.search(r"\b(?:static|reinterpret|const)_cast\s*<\s*" + _TAG + "$", before)):
        return "cast"
    if re.match(r"\s*\*\s*(?:const\s+)?\w+\s*=\s*(?:\(\s*" + _TAG + re.escape(name) + r"\s*\*|"
                r"(?:static|reinterpret)_cast\s*<\s*" + _TAG + re.escape(name) + r"\b)", after):
        return "cast"
    return "typed"


_CAST_TO = re.compile(r"(?:\(|_cast\s*<)\s*" + _TAG + r"([A-Za-z_]\w*)\s*\*")
_IDENT = re.compile(r"[A-Za-z_]\w*")


def overlay_types(texts: dict[str, str], scans: dict[str, FileScan]) -> dict[str, list[Finding]]:
    """overlay_type findings by file: the overlays (plain_structs()) of the files in scans that no file of the
    revision (texts) uses as a type, only casts other pointers to."""
    names = {name for scan in scans.values() for name, _, _ in scan.overlays}
    if names:   # only a name some text casts to can be an overlay
        names &= {match[1] for text in texts.values() if "*" in text for match in _CAST_TO.finditer(text)}
    cast, typed = set(), set()
    for text in texts.values():
        found = set(_IDENT.findall(text)) & names if names else None
        if not found:
            continue
        code = blank(text)
        for match in re.finditer(r"\b(?:" + "|".join(map(re.escape, sorted(found))) + r")\b", code):
            if match[0] not in typed:
                use = _type_use(code, match.start(), match.end(), match[0])
                (cast if use == "cast" else typed if use == "typed" else set()).add(match[0])
    out = collections.defaultdict(list)
    for rel, scan in scans.items():
        out[rel] += [Finding("overlay_type", text, line) for name, line, text in scan.overlays
                     if name in cast and name not in typed]
    return {rel: found for rel, found in out.items() if found}


def void_functions(scans: dict[str, FileScan], library: dict[str, tuple[list, list]],
                   classes: "ClassMap") -> dict[str, list[Finding]]:
    """void_function by file: a function's name cast to void *, put in a void * variable, or stored in a field that
    every class declaring it declares void *. A name is a function when some file declares or defines one by it
    and no class has it (a constructor's name is its class's)."""
    functions = {name.rsplit("::", 1)[-1] for sigs in [*(s.signatures for s in scans.values()),
                                                      *(sigs for sigs, *_ in library.values())]
                 for _, name, _ in sigs}
    functions -= set(classes.bases) | set(classes.aliases)
    void = set().union(*(s.void_fields for s in scans.values()))
    void -= set().union(*(s.typed_fields for s in scans.values()))
    out = collections.defaultdict(list)
    for rel, scan in scans.items():
        for name, field, text, line in scan.void_uses:
            if name.rsplit("::", 1)[-1] in functions and (not field or field in void):
                out[rel].append(Finding("void_function", text, line))
    return out


def relations(scans: dict[str, FileScan], config: "Config | None" = None,
              library: dict[str, tuple[list, list, dict]] | None = None,
              members: dict[str, list[Finding]] | None = None) -> dict[str, list[Finding]]:
    """Findings that depend on more than one file, by the file they are in: classes declared twice,
    extern "C" in headers on functions a C++ unit defines, parameters named differently in a prototype and its
    definition (library: library() of files read only to pair them), headers named after an address that no unit
    shares a name with, members in the wrong class, and the findings read again from the revision's texts
    (members: text_relations())."""
    classes = ClassMap(scans.values())
    out = duplicates(scans)
    for rel, found in (members or {}).items():
        out[rel] += found
    library = library or {}
    for rel, found in param_names([*sorted((rel, s.signatures) for rel, s in scans.items()),
                                   *sorted((rel, sigs) for rel, (sigs, *_) in library.items())], scans).items():
        out[rel] += found
    for rel, found in repeated_prototypes({rel: s.prototypes for rel, s in scans.items() if s.prototypes},
                                          {rel: protos for rel, (_, protos, _) in library.items() if protos},
                                          config).items():
        out[rel] += found
    for rel, found in void_functions(scans, library, classes).items():
        out[rel] += found
    for rel, found in misplaced_units(scans).items():
        out[rel] += found
    for rel, found in duplicate_types(scans).items():
        out[rel] += found
    if config is not None:
        for rel, found in undefined_members(scans, config).items():
            out[rel] += found
    for rel, found in typing_relations({**{rel: facts for rel, (*_, facts) in library.items()},
                                        **{rel: s.typing for rel, s in scans.items()}}, scans).items():
        out[rel] += found
    units = {Path(rel).stem for rel in scans if Path(rel).suffix.lower() not in HEADER_SUFFIXES}
    virtuals: dict[str, set[str]] = collections.defaultdict(set)
    for facts in [*(facts for *_, facts in library.values()), *(scan.typing for scan in scans.values())]:
        for owner, name in facts.get("virtuals", ()):
            virtuals[classes.resolve(owner)].add(name)
    declared: dict[str, set[str]] = collections.defaultdict(set)
    for facts in [*(facts for *_, facts in library.values()), *(scan.typing for scan in scans.values())]:
        for owner, name in facts.get("declared", ()):
            declared[classes.resolve(owner)].add(name)
    for rel, scan in scans.items():
        found = ownership(scan, classes) + base_this_casts(scan, classes)
        for owner, name, text, line in scan.typing.get("self_quals", ()):
            owner = classes.resolve(owner)
            if not any(name in virtuals.get(c, ()) for c in (owner, *classes.ancestors(owner))):
                found.append(Finding("self_qual_call", text, line))
        for owner, base, name, text, line in scan.typing.get("base_quals", ()):
            owner, base = classes.resolve(owner), classes.resolve(base)
            chain = {owner, *classes.ancestors(owner)}
            if base == owner or base not in chain or any(name in virtuals.get(c, ()) for c in chain):
                continue
            if not any(name in declared.get(c, ()) for c in chain - {base, *classes.ancestors(base)}):
                found.append(Finding("base_qual_call", text, line))   # nothing between them hides it
        found += [Finding("cross_cast", text, line) for declared, cast, text, line in scan.var_casts
                  if classes.unrelated(declared, cast)]
        if config is not None:
            found += [Finding("header_extern_c", f'extern "C" {name}', line)   # a C standard header's are C's own
                      for line, name in scan.c_functions
                      if config.cxx_linkage(name) and Path(rel).name not in _STANDARD_HEADERS]
            read = {f.text for f in (members or {}).get(rel, ()) if f.key == "extern_c_cxx"}   # from the source
            found += [Finding("extern_c_cxx", f'extern "C" {name}', line) for line, name in scan.c_definitions
                      if config.mangled_only(name) and f'extern "C" {name}' not in read]
        if Path(rel).suffix.lower() in HEADER_SUFFIXES and Path(rel).stem not in units:
            found += [Finding("address_unit", name, line) for line, name in address_unit(rel)]
        if found:
            out[rel] += found
    return dict(out)


def text_relations(texts: dict[str, str], pairs: Iterable[tuple[str, str]],
                   scans: dict[str, FileScan]) -> dict[str, list[Finding]]:
    """Cross-file findings read again from the revision's texts, for the files in scans: misowned_members(),
    overlay_types(), extern_c_after_cxx() and sdk_types_includes()."""
    out = collections.defaultdict(list)
    includes = Includes(texts)
    for found in (misowned_members(texts, pairs, scans), overlay_types(texts, scans),
                  extern_c_after_cxx(texts, scans, includes), sdk_types_includes(scans, includes),
                  literal_state_uses(texts, scans)):
        for rel, items in found.items():
            out[rel] += items
    return dict(out)


def misowned_members(texts: dict[str, str], pairs: Iterable[tuple[str, str]],
                     counted: Container[str]) -> dict[str, list[Finding]]:
    """misowned_member findings by file (tools/misowned.py), for the files in `counted`: texts are every C/C++ file
    of the revision (src/, include/, middleware/ and libs/), pairs its (symbols.txt, splits.txt) texts."""
    return {rel: [Finding(key, text, line) for line, key, text in found]
            for rel, found in misowned.misowned_members(texts, pairs, counted).items()}


# --- includes: what a game or middleware file sees ------------------------------------------------------------------
# configure.py's cflags_pso include folders, in its order (build/<version>/include holds generated headers only). With
# -nosyspath the compiler searches them for "..." and <...> alike, before the including file's folder: an SDK header's
# "types.h" is the game's include/types.h there, and the SDK's own types.h under the SDK's flags.

GAME_INCLUDE_DIRS = ("include", "include/clib", "src",
                     *(f"middleware/{folder}/include" for folder in MIDDLEWARE_FOLDERS),
                     "libs/dolphin/include", "libs/dolphin/include/dolphin")
SDK_TYPES = "libs/dolphin/include/dolphin/types.h"   # includes the SDK's libc headers (math.h's inline sqrtf)
GAME_ROOTS = ("src/pso/", "include/pso/")
_INCLUDE = re.compile(r'^[ \t]*#[ \t]*include[ \t]*[<"]([^">\n]+)[">]', re.M)


class Includes:
    """The headers files include, resolved against the revision's texts as the game's compiler finds them. An
    #include under #ifdef __cplusplus (or its #else) counts only for C++ (C) units; one under #if 0 or #ifndef
    __MWERKS__ never does."""

    def __init__(self, texts: dict[str, str]):
        self.texts = texts
        self._direct: dict[str, list[tuple[int, str, str | None, bool | None]]] = {}
        self._types: dict[tuple[str, bool], str | None] = {}

    def direct(self, rel: str, cxx: bool) -> list[tuple[int, str, str | None]]:
        """(line, spelled name, file or None) of each #include of rel a C++ (cxx) or C unit takes."""
        if rel not in self._direct:
            text, out = self.texts.get(rel, ""), []
            if "include" in text:
                blanked = _Blanked(text)
                kept = blanked.kept()
                lines, conditions = kept.split("\n"), _conditions(kept)
                for match in _INCLUDE.finditer(text):
                    line = blanked.line(match.start(1))
                    arms = conditions[line - 1]
                    if not lines[line - 1].lstrip().startswith("#") or ("0", True) in arms \
                            or ("__MWERKS__", False) in arms:
                        continue   # in a comment, or in an arm the compiler does not take
                    name = match[1].strip()
                    found = next((os.path.normpath(f"{d}/{name}") for d in GAME_INCLUDE_DIRS
                                  if os.path.normpath(f"{d}/{name}") in self.texts), None)
                    local = os.path.normpath(Path(rel).parent / name)
                    language = True if ("__cplusplus", True) in arms else False if ("__cplusplus", False) in arms \
                        else None
                    out.append((line, name, found or (local if local in self.texts else None), language))
            self._direct[rel] = out
        return [(line, name, found) for line, name, found, language in self._direct[rel]
                if language is None or language == cxx]

    def reached(self, rel: str, before: int, cxx: bool = True) -> dict[str, int]:
        """Every header rel's includes on lines before `before` bring in, with the line of the first that does."""
        out: dict[str, int] = {}
        for line, _, found in self.direct(rel, cxx):
            if line >= before or found is None or found in out:
                continue
            todo = [found]
            out[found] = line
            while todo:
                for _, _, inner in self.direct(todo.pop(), cxx):
                    if inner is not None and inner not in out:
                        out[inner] = line
                        todo.append(inner)
        return out

    def sdk_types(self, rel: str, cxx: bool = True) -> str | None:
        """The library header that includes SDK_TYPES on the way from library header rel, or None."""
        if (rel, cxx) not in self._types:
            self._types[rel, cxx] = None   # include guards make cycles harmless; this ends them
            for _, _, found in self.direct(rel, cxx):
                via = rel if found == SDK_TYPES else self.sdk_types(found, cxx) \
                    if found and found.startswith("libs/") else None
                if via:
                    self._types[rel, cxx] = via
                    break
        return self._types[rel, cxx]


def extern_c_after_cxx(texts: dict[str, str], scans: dict[str, FileScan],
                       includes: Includes) -> dict[str, list[Finding]]:
    """extern_c_cxx read from the source: a function a C++ source file declares or defines under extern "C" after its
    first declaration in the unit (in the file, or in a header an earlier #include brings in) gave it C++ linkage.
    CodeWarrior keeps the first linkage; the language rejects the second. Only free functions with the same
    parameter types count (others are overloads), and a name some declaration before it already gives C linkage is
    left alone."""
    facts: dict[str, dict] = {}

    def functions(rel: str) -> list[tuple[tuple, int, bool]]:
        """((name, parameter types), line, C linkage) of each free function rel declares or defines."""
        if rel not in facts:
            facts[rel] = scans[rel].typing if rel in scans else typing_facts(rel, _Blanked(texts[rel]))
        c_lines = set(map(tuple, facts[rel].get("c_functions", ())))
        return [((name, params), line, (name, line) in c_lines)
                for name, _, static, _, params, line, *_ in facts[rel]["functions"] if not static]

    out: dict[str, list[Finding]] = collections.defaultdict(list)
    for rel, scan in scans.items():
        if Path(rel).suffix.lower() not in CPP_SUFFIXES or not _EXTERN_C.search(texts.get(rel, "")):
            continue
        own = functions(rel)
        c_side = [(key, line) for key, line, c in own if c]
        if not c_side:
            continue
        names = {key[0] for key, _ in c_side}
        first: dict[tuple, tuple[int, bool]] = {}   # (name, parameter types) -> (line, C linkage) of the first
        for header, at in includes.reached(rel, max(line for _, line in c_side)).items():
            for key, _, c in functions(header):
                old = first.get(key)
                if key[0] not in names:
                    continue
                if old is None or at < old[0]:
                    first[key] = (at, c)
                elif at == old[0] and c:   # declarations behind one #include are not ordered: C wins, none judged
                    first[key] = (at, True)
        for key, line, c in own:
            if key not in first or line < first[key][0]:
                first[key] = (line, c)
        out[rel] += [Finding("extern_c_cxx", f'extern "C" {key[0]}', line) for key, line in c_side
                     if first[key][0] < line and not first[key][1]]
    return dict(out)


def sdk_types_includes(scans: dict[str, FileScan], includes: Includes) -> dict[str, list[Finding]]:
    """sdk_types findings: each #include in game code of a library header that includes the SDK's types.h, itself or
    through other library headers. That types.h brings in the SDK's libc headers, which game code takes from
    include/clib; their inline functions' statics then land in the game unit's object."""
    out: dict[str, list[Finding]] = {}
    for rel in scans:
        if rel.startswith(GAME_ROOTS):
            cxx = Path(rel).suffix.lower() not in (".c",)   # game headers are C++'s
            found = [Finding("sdk_types", f"<{name}> reaches <dolphin/types.h> through {via}", line)
                     for line, name, target in includes.direct(rel, cxx) if target and target.startswith("libs/")
                     for via in (target if target == SDK_TYPES else includes.sdk_types(target, cxx),) if via]
            if found:
                out[rel] = found
    return out


# --- switch labels ------------------------------------------------------------------------------------------------

_SWITCH = re.compile(r"\bswitch\s*\(")
_SWITCH_LABEL = re.compile(r"\bcase\s+((?:::|[^:;{}])+?)\s*:(?!:)|\bswitch\s*\(")
_INT_LABEL = re.compile(r"\(?\s*-?\s*(?:0[xX][0-9A-Fa-f]+|\d+)[uUlL]*\s*\)?")
_NAME_LABEL = re.compile(r"[A-Za-z_]\w*(?:::\w+)*")
# Bare numbers kept beside an enum's labels, by the enumerators' prefix and the number: each is a value nothing in
# the game sends or sets, so no enumerator names it, and the empty case still shapes the switch's compare tree.
LITERAL_LABELS_KEPT = {
    ("ENEMY_STATE_", 1): "no enemy or boss sends event 1; every handler's case is empty",
    ("ENEMY_STATE_", 10): "no enemy or boss sends event 10; every handler's case is empty",
    ("QUEST_LIST_ONLINE_", 10): "state 10 has a handler but nothing sets it",
}


def _switch_body(code: str, at: int) -> tuple[int, int] | None:
    """(open, close) of the braces of the switch whose `(` is at `at`, or None."""
    close = _parenthesis(code, at)
    if close is None:
        return None
    start = close + 1
    while start < len(code) and code[start].isspace():
        start += 1
    if start >= len(code) or code[start] != "{":
        return None
    return start, _matching(code, start)


def switch_labels(code: str) -> list[tuple[int, list[tuple[int, str]]]]:
    """(offset of `switch`, [(offset, label)]) of each switch in blanked code; a nested switch's labels are its own."""
    out = []
    for match in _SWITCH.finditer(code):
        body = _switch_body(code, match.end() - 1)
        if not body:
            continue
        labels, at = [], body[0] + 1
        while (found := _SWITCH_LABEL.search(code, at, body[1])) is not None:
            if found[1] is None:   # a nested switch: skip its body
                inner = _switch_body(code, found.end() - 1)
                at = inner[1] + 1 if inner else found.end()
                continue
            labels.append((found.start(1), " ".join(found[1].split())))
            at = found.end()
        out.append((match.start(), labels))
    return out


def mixed_case_labels(rel: str, blanked: "_Blanked") -> list[tuple[int, str]]:
    """(line, text) of each bare-number label in a game switch whose other labels name enumerators: the number is a
    value of the same enum written without its name. Numbers listed in LITERAL_LABELS_KEPT are left."""
    if not rel.startswith(_GAME_ROOTS):
        return []
    code, out = blanked(), []
    for _, labels in switch_labels(code):
        names = [label for _, label in labels if _NAME_LABEL.fullmatch(label)]
        if not names:
            continue
        for offset, label in labels:
            if not _INT_LABEL.fullmatch(label):
                continue
            value = int(label.strip("()uUlL ").replace(" ", ""), 0)
            if any((prefix, value) in LITERAL_LABELS_KEPT for prefix in
                   {prefix for name in names for prefix, _ in LITERAL_LABELS_KEPT if name.startswith(prefix)}):
                continue
            out.append((blanked.line(offset), f"case {label} beside case {names[0]}"))
    return out


PARSED.update({
    "mixed_case_labels": lambda rel, text, blanked: mixed_case_labels(rel, blanked) if "case" in text else [],
})

# A class's states: `enum <Class>_state` (or `_mode`) in a header names the values of its mode, next_mode or state
# field; a class without one takes its nearest base's. The enum covers a field (or the state setter) the class's
# members already use with one of its enumerators: an enemy's `state` is often a step inside a mode, not a mode.
_STATE_ENUM = re.compile(r"\benum\s+(\w+)_(?:state|mode)\s*\{([^{}]*)\}")
_ENUMERATOR = re.compile(r"\s*([A-Za-z_]\w*)\s*(?:=\s*(.+?))?\s*$", re.S)
_STATE_VALUE = r"\(?-?(?:0[xX][0-9A-Fa-f]+|\d+)[uUlL]*\)?|[A-Za-z_]\w*"
_OWN = r"(?:\bthis->|(?<![\w.>]))"
_STATE_USE = re.compile(
    rf"{_OWN}(transition_enemy_state|set_next_mode|set_state|change_state)\s*\(\s*({_STATE_VALUE})\s*\)"
    rf"|{_OWN}(mode|next_mode|state)\s*(?:==|!=|=(?!=))\s*({_STATE_VALUE})(?=\s*[;),?&|])"
    rf"|(?<![\w.>])({_STATE_VALUE})\s*(?:==|!=)\s*(?:this->)?(mode|next_mode|state)\b(?!\s*[.\[(-])")
_STATE_SWITCH = re.compile(r"\bswitch\s*\(\s*(?:\(\s*\w+\s*\)\s*)?(?:this->)?(mode|next_mode|state)\s*\)")
_STATE_SETTERS = {"transition_enemy_state", "set_next_mode", "set_state", "change_state"}


def _int_value(text: str) -> int | None:
    text = text.replace(" ", "").strip("()").rstrip("uUlL")
    try:
        return int(text, 0)
    except ValueError:
        return None


def state_enums(texts: dict[str, str]) -> dict[str, dict[str, int]]:
    """Class -> {enumerator: value} of each `enum <Class>_state` / `<Class>_mode` in the game's headers; an
    enumerator whose value is not a number or an earlier enumerator ends the implicit count."""
    out: dict[str, dict[str, int]] = {}
    for rel, text in texts.items():
        if not rel.startswith(GAME_ROOTS) or "enum" not in text or not _STATE_ENUM.search(text):
            continue
        for match in _STATE_ENUM.finditer(blank(text)):
            names, value = {}, -1
            for item in match[2].split(","):
                found = _ENUMERATOR.fullmatch(item)
                if not item.strip() or not found:
                    continue
                if found[2] is None:
                    value = None if value is None else value + 1
                else:
                    value = names.get(found[2].strip(), _int_value(found[2]))
                if value is None:
                    break
                names[found[1]] = value
            if names:
                out.setdefault(match[1], {}).update(names)
    return out


def literal_state_uses(texts: dict[str, str], scans: dict[str, FileScan]) -> dict[str, list[Finding]]:
    """literal_state_use findings: in a member of a class with a state enum (its own, else its nearest base's), a
    number passed to its state setter, compared with or assigned to its mode, next_mode or state field, or written
    as a label of a switch on that field, where the enum has an enumerator of that value and the class's members use
    that setter or field with an enumerator elsewhere. Ordering compares (a count bound, `mode >= 12`) are not
    counted."""
    enums = state_enums(texts)
    if not enums:
        return {}
    classes = ClassMap(scans.values())
    used, numbers = set(), []
    for rel in scans:
        text = texts.get(rel)
        if not rel.startswith(GAME_ROOTS) or not text or "::" not in text:
            continue
        blanked = _Blanked(text)
        code = None
        for definition in blanked.defs():
            owner = definition.owner
            if not owner or definition.open >= definition.end:
                continue
            owner = classes.resolve(owner)
            key = owner if owner in enums else None
            if key is None:
                bases = [base for base in classes.ancestors(owner) if base in enums]
                if len(bases) != 1:
                    continue
                key = bases[0]
            code = code or blanked()
            body = code[definition.open:definition.end]
            # a local or parameter of that name hides the field (dispatch_action's `state` is the mode it handles)
            hidden = {name for name in ("mode", "next_mode", "state")
                      if re.search(rf"(?<![\w>.])(?!return\b|case\b|else\b|goto\b|delete\b)[A-Za-z_]\w*(?:\s+\**|\s*\*+\s*){name}"
                                   rf"\s*[;=,)\[]", code[definition.params[0]:definition.end])}
            if definition.name.endswith("dispatch_action"):
                hidden.discard("state")
            uses = []
            for match in _STATE_USE.finditer(body):
                field, value = next((match[g], match[v]) for g, v in ((1, 2), (3, 4), (6, 5)) if match[g])
                if field not in hidden or "this->" in match[0]:
                    uses.append((match.start(2 if match[1] else 4 if match[3] else 5), field, value))
            for match in _STATE_SWITCH.finditer(body):
                if match[1] in hidden and "this->" not in match[0]:
                    continue
                for offset, label in next((labels for at, labels in switch_labels(body[match.start():])
                                           if at == 0), []):
                    uses.append((match.start() + offset, match[1], label))
            for offset, field, value in uses:
                field = "setter" if field in _STATE_SETTERS else field
                if value in enums[key]:
                    used.add((owner, key, field))
                elif (number := _int_value(value)) is not None:
                    numbers.append((rel, blanked.line(definition.open + offset), owner, key, field, value, number))
    out: dict[str, list[Finding]] = {}
    for rel, line, owner, key, field, literal, number in numbers:
        named = [name for name, value in enums[key].items() if value == number]
        if named and ((owner, key, field) in used or (key, key, field) in used):
            out.setdefault(rel, []).append(Finding("literal_state_use", f"{literal} for {named[0]} in {owner}", line))
    return out


TREE_CHECKS |= {"literal_state_use"}


# --- reading revisions -------------------------------------------------------------------------------------------

class Repo:
    def __init__(self, git_dir: str | None):
        self.prefix = ["git", "-c", "core.quotePath=false", *(["--git-dir", git_dir] if git_dir else ["-C", str(ROOT)])]
        self.bare = bool(git_dir)

    def git(self, *args: str, check: bool = True) -> bytes:
        result = subprocess.run([*self.prefix, *args], capture_output=True)
        if check and result.returncode:
            raise SystemExit(f"git {' '.join(args)}: {result.stderr.decode(errors='replace').strip()}")
        return result.stdout

    def exists(self, rev: str) -> bool:
        return subprocess.run([*self.prefix, "rev-parse", "--verify", "--quiet", rev + "^{commit}"],
                              capture_output=True).returncode == 0

    def commit(self, rev: str) -> str | None:
        if rev == WORKTREE:
            return None
        return self.git("rev-parse", "--verify", rev + "^{commit}").decode().strip()

    def files(self, rev: str, roots: Iterable[str], keep=lambda rel: True,
              limit: int | None = MAX_FILE) -> Iterator[tuple[str, str]]:
        """(path, text) of every file under roots at a revision, or in the working tree (files over limit skipped)."""
        limit = limit or float("inf")
        if rev == WORKTREE:
            listing = self.git("ls-files", "-z", "-c", "-o", "--exclude-standard", "--", *roots)
            for rel in sorted(set(listing.decode("utf-8", "surrogateescape").split("\0")) - {""}):
                path = ROOT / rel
                if keep(rel) and path.is_file() and path.stat().st_size <= limit:
                    yield rel, path.read_text(encoding="utf-8", errors="replace")
            return
        blobs = []
        for entry in self.git("ls-tree", "-r", "-z", "-l", rev, "--", *roots).split(b"\0"):
            meta, _, name = entry.partition(b"\t")
            parts = meta.split()
            rel = name.decode("utf-8", "surrogateescape")
            if len(parts) == 4 and parts[1] == b"blob" and keep(rel) and parts[3].isdigit() \
                    and int(parts[3]) <= limit:
                blobs.append((rel, parts[2]))
        yield from self.blobs(blobs)

    def blobs(self, blobs: list[tuple[str, bytes]]) -> Iterator[tuple[str, str]]:
        if not blobs:
            return
        process = subprocess.Popen([*self.prefix, "cat-file", "--batch"], stdin=subprocess.PIPE,
                                   stdout=subprocess.PIPE)
        assert process.stdin and process.stdout
        feeder = threading.Thread(target=lambda: (process.stdin.write(b"".join(o + b"\n" for _, o in blobs)),
                                                  process.stdin.close()), daemon=True)
        feeder.start()
        for rel, _ in blobs:
            header = process.stdout.readline().split()
            if len(header) < 3:
                continue
            data = process.stdout.read(int(header[2]))
            process.stdout.read(1)
            yield rel, data.decode("utf-8", errors="replace")
        feeder.join()
        process.stdout.close()
        process.wait()

    def paths(self, rev: str, roots: Iterable[str]) -> list[str]:
        """Every file path under roots at a revision, or in the working tree."""
        if rev == WORKTREE:
            out = self.git("ls-files", "-z", "-c", "-o", "--exclude-standard", "--", *roots)
        else:
            out = self.git("ls-tree", "-r", "-z", "--name-only", rev, "--", *roots)
        return sorted(set(out.decode("utf-8", "surrogateescape").split("\0")) - {""})

    def read(self, rev: str, paths: list[str], limit: int | None = MAX_FILE) -> dict[str, str]:
        """{path: text} of the given paths at a revision (missing paths left out)."""
        wanted = set(paths)
        roots = sorted(wanted) if len(wanted) <= 500 else sorted({p.split("/", 1)[0] for p in wanted})
        return dict(self.files(rev, roots, keep=lambda rel: rel in wanted, limit=limit)) if wanted else {}

    def diff(self, base: str, head: str, roots: Iterable[str]) -> tuple[list[str], dict[str, list[Hunk]]]:
        """Paths changed between base and head, and the hunks of each: (lines base removed, lines head added)."""
        args = ["diff", "-U0", "--text", "--no-renames", "--no-color", "--no-ext-diff", base]
        if head != WORKTREE:
            args.append(head)
        out = self.git(*args, "--", *roots).decode("utf-8", "surrogateescape")
        hunks: dict[str, list[Hunk]] = {}
        changed, current, header, old = [], None, False, None
        for line in out.splitlines():
            if line.startswith("diff --git "):
                current, header, old = None, True, None
            elif header and line.startswith("--- "):   # ---/+++ are headers only before the first @@
                old = _diff_path(line[4:])
            elif header and line.startswith("+++ "):
                current = _diff_path(line[4:]) or old
                changed.append(current)
                hunks.setdefault(current, [])
            elif line.startswith("@@") and current is not None:
                header = False
                hunk = re.match(r"@@ -(\d+)(?:,(\d+))? \+(\d+)(?:,(\d+))? @@", line)
                if hunk:
                    old_at, old_n, new_at, new_n = (int(n) if n is not None else 1 for n in hunk.groups())
                    hunks[current].append((range(old_at, old_at + old_n), range(new_at, new_at + new_n)))
        if head == WORKTREE:
            untracked = self.git("ls-files", "-z", "-o", "--exclude-standard", "--", *roots)
            for rel in untracked.decode("utf-8", "surrogateescape").split("\0"):
                if rel and (ROOT / rel).is_file():
                    changed.append(rel)
                    lines = len((ROOT / rel).read_text(errors="replace").splitlines())
                    hunks[rel] = [(range(0), range(1, lines + 2))]
        return sorted(set(changed)), hunks


def _diff_path(field: str) -> str | None:
    """The path of a diff's ---/+++ line less its a/ or b/ (None for /dev/null). Git quotes a path holding special
    characters and ends one holding a space with a tab."""
    field = field.rstrip("\t")
    if field == "/dev/null":
        return None
    if len(field) > 1 and field[0] == field[-1] == '"':
        field = field[1:-1]
    return field[2:]


def source_file(rel: str) -> bool:
    return Path(rel).suffix.lower() in SOURCE_SUFFIXES


# --- symbols.txt and config.yml -------------------------------------------------------------------------------

_SYMBOL = re.compile(r"^(\S+)\s*=\s*([.\w]+):(0x[0-9A-Fa-f]+);\s*//(.*)$")
_PLACEHOLDER = re.compile(r"(?:^|_)(?:fn|func|sub|lbl|FUN|DAT|PTR|dat)_[0-9A-Fa-f]{6,16}|_[0-9A-Fa-f]{8}(?:_|$)|"
                          r"__(?:sub|data)_[0-9A-Fa-f]{6,16}")
_SLOT = re.compile(r"\bvfunc_?\d+(?!\d)|^vf\d+$|__vt\d+(?!\d)")
_FLAT = BY_KEY["flat_name"].regex
_MEMBER = re.compile(r"__(\d+)([A-Za-z_]\w*)")   # CodeWarrior's member mangling: name__<length><class>...


def symbols(text: str) -> dict[tuple[str, int], tuple[str, str]]:
    out = {}
    for line in text.splitlines():
        match = _SYMBOL.match(line.strip())
        if match:
            kind = re.search(r"\btype:(\w+)", match[4])
            out[(match[2], int(match[3], 16))] = (match[1], kind[1] if kind else "")
    return out


def name_flags(name: str, kind: str) -> list[str]:
    flags = []
    if _FLAT.fullmatch(name):
        prefix, method = name.split("__", 1)
        flags.append(f"flat C name (as a member of {prefix}: {method}__{len(prefix)}{prefix}"
                     f"{'F...' if kind == 'function' else ''})")
    owner, member = None, _MEMBER.search(name)
    if member and int(member[1]) <= len(member[2]):
        owner = member[2][:int(member[1])]
        if not any(IMAGE[0] <= int(m[1], 16) < IMAGE[1] for m in _UNIT_ADDRESS.finditer(owner)):
            owner = None
    if _PLACEHOLDER.search(name.replace(owner, "", 1) if owner else name):
        flags.append("named after its address")
    if _SLOT.search(name):
        flags.append("named after a vtable slot")
    if owner:
        flags.append(f"member of {owner}, a class named after an address")
    return flags


def force_active(text: str) -> list[str]:
    block = re.search(r"^force_active:\n((?:[ \t]*(?:-.*)?\n|[ \t]*#.*\n)*)", text, re.M)
    return [] if not block else [x.strip().strip("\"'") for x in re.findall(r"^\s*-\s*(.+?)\s*$", block[1], re.M)]


def extract_symbols(text: str) -> list[str]:
    """The symbols config.yml's `extract` entries write out of the DOL (none if configure would refuse the block)."""
    try:
        return [e["symbol"] for e in extract_values(text) if "symbol" in e]
    except ValueError:
        return []


_CONFIG_PATHS = re.compile(r"^(symbols|splits):\s*(\S+)", re.M)
_SPLIT_TEXT = re.compile(r"^\s+\.text\s+start:(0x[0-9A-Fa-f]+)\s+end:(0x[0-9A-Fa-f]+)")


def split_units(text: str) -> list[tuple[int, int, str]]:
    """(start, end, unit) of every unit's .text in a splits.txt, sorted."""
    out, unit = [], None
    for line in text.splitlines():
        if line and not line[0].isspace() and line.endswith(":"):
            unit = line[:-1]
        elif unit:
            found = _SPLIT_TEXT.match(line)
            if found:
                out.append((int(found[1], 16), int(found[2], 16), unit))
    return sorted(out)


def _unit_at(units: list[tuple[int, int, str]], starts: list[int], address: int) -> str | None:
    index = bisect.bisect_right(starts, address) - 1
    return units[index][2] if index >= 0 and units[index][0] <= address < units[index][1] else None


_MIDDLEWARE = re.compile(r"^MIDDLEWARE\b[^=\n]*=\s*\[.*?(0x[0-9A-Fa-f]+)", re.M | re.S)
_MIDDLEWARE_END = re.compile(r"^MIDDLEWARE_END\s*=\s*(0x[0-9A-Fa-f]+)", re.M)


def middleware(configure: str) -> tuple[int, int] | None:
    """Where configure.py links its prebuilt C libraries: from the first start in its MIDDLEWARE list to
    MIDDLEWARE_END (None when it does not say)."""
    start, end = _MIDDLEWARE.search(configure), _MIDDLEWARE_END.search(configure)
    return (int(start[1], 16), int(end[1], 16)) if start and end else None


_FREE_SYMBOL = re.compile(r"([A-Za-z_]\w*?)__F\w*")   # CodeWarrior's free function: name__F<parameters>


@dataclass
class Config:
    linkage: dict[str, set[str]]   # function name -> the units defining it
    middleware: set[str] = dataclasses.field(default_factory=set)   # units of the prebuilt C libraries
    pairs: list[tuple[str, str]] = dataclasses.field(default_factory=list)   # (symbols.txt, splits.txt) texts
    repo: "Repo | None" = None
    rev: str | None = None
    c_defined: dict[str, set[str]] = dataclasses.field(default_factory=dict)   # unit -> its extern "C" definitions
    sources: list[str] | None = None   # the library C++ sources at rev (read lazily)
    free: dict[str, set[str]] | None = None   # free function name -> its symbols (functions())

    def c_definitions(self, unit: str) -> set[str]:
        """The functions the unit's source (the C++ file under a library root whose path ends with the unit's name)
        defines under `extern "C"`. Only a library's own source is read: the game's C++ has no C entry points, and an
        `extern "C"` around one of its definitions is the same debt as the header's."""
        if unit not in self.c_defined:
            if self.repo is None or self.rev is None:
                return set()
            if self.sources is None:
                self.sources = [p for p in self.repo.paths(self.rev, LIBRARY_ROOTS)
                                if Path(p).suffix.lower() in CPP_SUFFIXES]
            rels = [rel for rel in self.sources if rel == unit or rel.endswith("/" + unit)]
            texts = self.repo.read(self.rev, rels, None) if rels else {}
            self.c_defined[unit] = set().union(*(extern_c_definitions(text) for text in texts.values()))
        return self.c_defined[unit]

    def functions(self, name: str) -> tuple[set[str], set[str]]:
        """(symbols, units) of the free functions named `name`: its C symbol and its C++ ones (name__F...)."""
        if self.free is None:
            self.free = collections.defaultdict(set)
            for symbol in self.linkage:
                mangled = _FREE_SYMBOL.fullmatch(symbol)
                if mangled or not re.search(r"__\d|[^\w]", symbol):
                    self.free[mangled[1] if mangled else symbol].add(symbol)
        symbols = self.free.get(name, set())
        return symbols, set().union(*(self.linkage[s] for s in symbols)) if symbols else set()

    def mangled_only(self, name: str) -> bool:
        """True when symbols.txt has C++ functions named `name` (name__F...) and no C one."""
        return name not in self.linkage and bool(self.functions(name)[0])

    def cxx_linkage(self, name: str) -> bool:
        """True when a C++ unit, and no C unit, defines the function with C++ linkage. A middleware unit is never
        C++: the libraries are C, whatever the unit's file is called. A definition under `extern "C"` in the
        library unit's own source has C linkage (the runtime's and the SDK's .cpp files define their C entry points
        so); one that only takes it from a header's prototype, or a game unit's, does not."""
        units = self.linkage.get(name, ())
        return any(Path(u).suffix.lower() in CPP_SUFFIXES and u not in self.middleware
                   and name not in self.c_definitions(u) for u in units) and \
            not any(Path(u).suffix.lower() == ".c" for u in units)


def read_config(repo: "Repo", rev: str) -> Config:
    """Every config.yml's symbols.txt and splits.txt at a revision: which unit defines each function, and which
    units start in configure.py's middleware range."""
    configs = [p for p in repo.paths(rev, ["config"]) if p.endswith("config.yml")]
    pairs = []
    for text in repo.read(rev, configs, None).values():
        paths = dict(_CONFIG_PATHS.findall(text))
        if "symbols" in paths:
            pairs.append((paths["symbols"], paths.get("splits")))
    texts = repo.read(rev, sorted({p for pair in pairs for p in pair if p}), None)
    config = Config(collections.defaultdict(set), repo=repo, rev=rev)
    libraries = middleware(repo.read(rev, ["configure.py"], None).get("configure.py", ""))
    for symbols_path, splits_path in sorted(set(pairs)):
        config.pairs.append((texts.get(symbols_path, ""), texts.get(splits_path, "") if splits_path else ""))
        units = split_units(texts.get(splits_path, "")) if splits_path else []
        starts = [u[0] for u in units]
        if libraries:
            config.middleware.update(unit for start, _, unit in units if libraries[0] <= start < libraries[1])
        for line in texts.get(symbols_path, "").splitlines():
            match = _SYMBOL.match(line.strip())
            if not match or match[2] != ".text" or not re.search(r"\btype:function\b", match[4]):
                continue
            unit = _unit_at(units, starts, int(match[3], 16))
            if unit:
                config.linkage[match[1]].add(unit)
    return config


def config_review(repo: Repo, base: str, head: str, changed: list[str] | None = None) -> dict:
    """Symbols the change renamed or added (flagged when the name is flat or still a placeholder), and
    force_active and extract entries the change left naming no symbol (added, or stale after a rename)."""
    if changed is None:
        changed, _ = repo.diff(base, head, ["config"])
    renames, added, stale = [], [], []
    cache: dict[tuple[str, str], str] = {}

    def text(rev: str, path: str) -> str:
        if (rev, path) not in cache:
            cache[(rev, path)] = repo.read(rev, [path], None).get(path, "")
        return cache[(rev, path)]

    for path in changed:
        if not path.endswith("symbols.txt"):
            continue
        before, after = symbols(text(base, path)), symbols(text(head, path))
        for key, (name, kind) in sorted(after.items(), key=lambda item: item[0][1]):
            old = before.get(key)
            where = {"file": path, "section": key[0], "address": f"0x{key[1]:08X}", "type": kind}
            flags = name_flags(name, kind)
            if old and old[0] != name:
                renames.append({**where, "old": old[0], "new": name, "flags": flags})
            elif not old and flags:
                added.append({**where, "name": name, "flags": flags})

    configs = {p for p in changed if p.endswith("config.yml")}
    if any(p.endswith("symbols.txt") for p in changed):
        configs.update(p for p in repo.paths(head, ["config"]) if p.endswith("config.yml"))
    for path in sorted(configs):
        def unresolved(rev: str) -> set[str]:
            config = text(rev, path)
            symbols_path = re.search(r"^symbols:\s*(\S+)", config, re.M)
            if not symbols_path:
                return set()
            names = {n for n, _ in symbols(text(rev, symbols_path[1])).values()}
            return {n for n in force_active(config) + extract_symbols(config) if n not in names}
        stale += [{"file": path, "name": n} for n in sorted(unresolved(head) - unresolved(base))]
    return {"renames": renames, "added_symbols": added, "stale_force_active": stale}


# --- comparing two revisions --------------------------------------------------------------------------------------

OWNERSHIP_TITLE = "Members in the wrong class (not in the total)"


def _row(key: str) -> dict:
    if key in OWNERSHIP:
        return {"key": key, "name": OWNERSHIP[key][0], "example": OWNERSHIP[key][1], "group": "ownership",
                "category": OWNERSHIP_TITLE}
    p = BY_KEY[key]
    return {"key": key, "name": p.name, "example": p.example, "group": p.group, "category": GROUPS[p.group],
            **({"fix": p.fix} if p.fix else {})}


def library(texts: Iterable[tuple[str, str]]) -> dict[str, tuple[list, list, dict]]:
    """(signatures(), free_prototypes() of a public header, typing_facts()) of library files (LIBRARY_ROOTS)."""
    out = {}
    for rel, text in texts:
        if source_file(rel):
            blanked = _Blanked(text)
            header = Path(rel).suffix.lower() in HEADER_SUFFIXES and _public(rel)
            out[rel] = (signatures(blanked), free_prototypes(blanked) if header else [], typing_facts(rel, blanked))
    return out


def counted(rel: str) -> bool:
    """True for files under SOURCE_ROOTS (the ones counted), False for library files."""
    return any(rel.startswith(root + "/") for root in SOURCE_ROOTS)


def tree_report(repo: Repo, rev: str, top: int) -> dict:
    texts = dict(repo.files(rev, (*SOURCE_ROOTS, *LIBRARY_ROOTS), keep=source_file))
    with judged_by(repo, rev):
        scans = {rel: scan_file(rel, text) for rel, text in texts.items() if counted(rel)}
    config = read_config(repo, rev)
    related = relations(scans, config, library((rel, t) for rel, t in texts.items() if not counted(rel)),
                        text_relations(texts, config.pairs, scans))
    totals, per_file = collections.Counter(), {}
    for rel, scan in scans.items():
        found = related.get(rel, [])
        totals.update(scan.counts)
        totals.update(f.key for f in found)
        per_file[rel] = sum(scan.counts.values()) + sum(f.key not in OWNERSHIP for f in found)   # debt only
    return {"revision": rev, "files": len(scans), "total": sum(totals[p.key] for p in CATALOG),
            "categories": [{**_row(p.key), "count": totals[p.key]} for p in CATALOG],
            "ownership": [{**_row(k), "count": totals[k]} for k in OWNERSHIP],
            "worst_files": [{"path": rel, "count": n} for rel, n in
                            sorted(per_file.items(), key=lambda item: -item[1])[:top] if n]}


def _placed(counts: collections.Counter, found: list[tuple[str, Finding]]) -> list[tuple[str, Finding]]:
    """The findings in `found` (taken in path and line order) that account for `counts`, a multiset of identities."""
    left, out = collections.Counter(counts), []
    for rel, f in sorted(found, key=lambda item: (item[0], item[1].line)):
        if left[identity(f)] > 0:
            left[identity(f)] -= 1
            out.append((rel, f))
    return out


def _hunk(hunks: dict[str, list[Hunk]], rel: str, line: int, side: int) -> int | None:
    """The hunk of rel holding line among the lines base removed (side 0) or head added (side 1)."""
    found = hunks.get(rel, ())
    index = bisect.bisect_right(found, line, key=lambda hunk: hunk[side].start) - 1   # sorted, disjoint per side
    return index if index >= 0 and line in found[index][side] else None


def compare(repo: Repo, base: str, head: str) -> dict:
    changed, hunks = repo.diff(base, head, SOURCE_ROOTS)
    config_changed, _ = repo.diff(base, head, ["config"])
    head_config = read_config(repo, head)
    changed = {p for p in changed if source_file(p)}
    # A file whose KEPT_FORMS entries changed is judged again on both sides even if its text did not change.
    base_kept = kept_files(revision_kept_forms(repo, base))
    head_kept = kept_files(KEPT_FORMS if head == WORKTREE else revision_kept_forms(repo, head))
    changed |= {rel for rel in base_kept.keys() | head_kept.keys()
                if base_kept.get(rel) != head_kept.get(rel) and source_file(rel)}
    base_text = repo.read(base, sorted(changed))
    head_files = dict(repo.files(head, (*SOURCE_ROOTS, *LIBRARY_ROOTS), keep=source_file))
    head_text, head_scans = {}, {}   # the whole head tree, for totals and the class map
    with judged_by(repo, head):
        for rel, text in head_files.items():
            if not counted(rel):
                continue
            head_scans[rel] = scan_file(rel, text, keep=rel in changed)
            if rel in changed:
                head_text[rel] = text
    with judged_by(repo, base):
        base_changed = {rel: scan_file(rel, text, keep=True) for rel, text in base_text.items()}
    base_scans = {rel: s for rel, s in head_scans.items() if rel not in head_text}
    base_scans.update(base_changed)
    library_changed = set(repo.diff(base, head, LIBRARY_ROOTS)[0])
    library_text = {rel: t for rel, t in repo.read(base, sorted(library_changed)).items()
                    if source_file(rel) and not counted(rel)}
    head_library = library((rel, t) for rel, t in head_files.items() if not counted(rel))
    base_library = {rel: s for rel, s in head_library.items() if rel not in library_changed}
    base_library.update(library(library_text.items()))
    base_files = {rel: t for rel, t in head_files.items() if rel not in changed and rel not in library_changed}
    base_files.update(base_text)
    base_files.update(library_text)
    base_config = read_config(repo, base) if config_changed else head_config

    # Whole-tree totals: head counted directly, base = head with the changed files swapped back.
    head_totals, base_totals = collections.Counter(), collections.Counter()
    for scan in head_scans.values():
        head_totals.update(scan.counts)
    for scan in base_scans.values():
        base_totals.update(scan.counts)
    # extern "C" in headers is judged against the head's config on both sides, so only header edits move it. A
    # member's class is judged against each side's own config, since a rename changes symbols.txt and source together.
    head_own = relations(head_scans, head_config, head_library,
                         text_relations(head_files, head_config.pairs, head_scans))
    for rel, found in renamed_blobs(base_changed.values(), head_scans, head_text).items():
        head_own[rel] = head_own.get(rel, []) + found
    base_own = relations(base_scans, head_config, base_library,
                         text_relations(base_files, base_config.pairs, base_scans))
    for found in head_own.values():
        head_totals.update(f.key for f in found)
    for found in base_own.values():
        base_totals.update(f.key for f in found)

    # Added and removed: the change's findings as a multiset of (category, text, line), so code that only moves
    # (between functions or files) cancels out, and debt that reads the same as debt the change removed elsewhere
    # does not. Findings across files can change in files the change did not
    # touch (a class gained or lost a base, a class's other copy went away), so they are compared over the whole
    # tree.
    head_found = {rel: _in_context(head_scans[rel].found, head_text[rel]) for rel in head_text}
    base_found = {rel: _in_context(scan.found, base_text[rel]) for rel, scan in base_changed.items()}
    head_own = {rel: _in_context(found, head_files.get(rel, "")) for rel, found in head_own.items()}
    base_own = {rel: _in_context(found, base_files.get(rel, "")) for rel, found in base_own.items()}
    after = collections.Counter(identity(f) for side in (head_found, head_own) for found in side.values() for f in found)
    before = collections.Counter(identity(f) for side in (base_found, base_own) for found in side.values()
                                 for f in found)
    rise = after - before
    fall = before - after
    added, removed = collections.Counter(), collections.Counter()
    for (key, *_), n in rise.items():
        added[key] += n
    for (key, *_), n in fall.items():
        removed[key] += n

    # Where they are: the rise on lines head added (and in files a cross-file finding moved in), the fall on lines
    # base removed. A hunk that replaces lines nets each check within it, so rewriting a debt line (renaming a
    # variable on it) is neither added nor removed debt.
    risen, fallen = [], []
    for rel in head_text:
        lines = {n for _, add in hunks.get(rel, ()) for n in add}
        risen += [(rel, f) for f in head_found[rel] + head_own.get(rel, []) if f.line in lines]
    for rel, found in head_own.items():
        if rel not in head_text:
            risen += [(rel, f) for f in found]
    for rel, scan in base_changed.items():
        lines = {n for gone, _ in hunks.get(rel, ()) for n in gone}
        fallen += [(rel, f) for f in base_found[rel] + base_own.get(rel, []) if f.line in lines]
    replaced = collections.Counter((rel, _hunk(hunks, rel, f.line, 0), f.key) for rel, f in _placed(fall, fallen))
    placed = _placed(rise, risen)
    # A cross-file finding can appear on a line the change kept (its partner changed): list it there.
    rest = rise - collections.Counter(identity(f) for _, f in placed)
    listed = {id(f) for _, f in placed}
    kept = [(rel, f) for rel in head_text for f in head_own.get(rel, []) if id(f) not in listed]
    new = []
    for rel, f in placed + _placed(rest, kept):
        at = (rel, _hunk(hunks, rel, f.line, 1), f.key)
        if at[1] is not None and replaced[at] > 0:
            replaced[at] -= 1
            added[f.key] -= 1
            removed[f.key] -= 1
        else:
            new.append({"key": f.key, "path": rel, "line": f.line, "text": f.text})

    rows = [{**_row(key), "base": base_totals[key], "head": head_totals[key], "added": added[key],
             "removed": removed[key]} for key in [*BY_KEY, *OWNERSHIP]]
    debt = [r for r in rows if r["group"] != "ownership"]
    return {
        "version": 2, "base": base, "head": head, "base_commit": repo.commit(base), "head_commit": repo.commit(head),
        "files_changed": len(head_text.keys() | base_text.keys()),
        "categories": rows,
        "total": {k: sum(r[k] for r in debt) for k in ("base", "head", "added", "removed")},
        "ownership_total": {k: sum(r[k] for r in rows if r["group"] == "ownership")
                            for k in ("base", "head", "added", "removed")},
        "new": new, **config_review(repo, base, head, config_changed),
    }


# --- output ---------------------------------------------------------------------------------------------------------

def _grouped(rows: list[dict]) -> list[tuple[str, list[dict]]]:
    """Rows under their category, in catalog order (ownership last)."""
    titles = list(dict.fromkeys(r["category"] for r in rows))
    return [(title, [r for r in rows if r["category"] == title]) for title in titles]


def print_compare(result: dict, limit: int) -> None:
    total = result["total"]
    print(f"Source quality: {result['base']} -> {result['head']} ({result['files_changed']} source files changed)")
    print(f"Debt {total['head'] - total['base']:+,}: removed {total['removed']:,}, added {total['added']:,}; "
          f"tree {total['base']:,} -> {total['head']:,}")
    width = max(len(r["name"]) for r in result["categories"])
    print(f"\n  {'check':<{width}}  {'removed':>8} {'added':>7} {'net':>7} {'total':>8}")
    groups = _grouped(result["categories"])
    last = [title for title, rows in groups if rows[0]["group"] != "ownership"][-1]   # the total follows the debt
    for title, rows in groups:
        print(f"{title}")
        for r in rows:
            print(f"  {r['name']:<{width}}  {r['removed']:>8,} {r['added']:>7,} {r['head'] - r['base']:>+7,} "
                  f"{r['head']:>8,}")
        if title == last:
            print(f"  {'Total debt':<{width}}  {total['removed']:>8,} {total['added']:>7,} "
                  f"{total['head'] - total['base']:>+7,} {total['head']:>8,}")
    if result["new"]:
        print(f"\nNew debt on added lines ({len(result['new'])}):")
        for f in result["new"][:limit]:
            print(f"  {f['path']}:{f['line']}  [{f['key']}]  {f['text']}")
        if len(result["new"]) > limit:
            print(f"  ... {len(result['new']) - limit} more (--limit)")
    flagged = [r for r in result["renames"] if r["flags"]]
    if result["renames"]:
        print(f"\nRenamed symbols ({len(result['renames'])}, {len(flagged)} flagged):")
        for r in result["renames"][:limit]:
            print(f"  {r['address']}  {r['old']} -> {r['new']}")
            for flag in r["flags"]:
                print(f"      ! {flag}")
    if result["added_symbols"]:
        print(f"\nNew symbols with placeholder or flat names ({len(result['added_symbols'])}):")
        for r in result["added_symbols"][:limit]:
            print(f"  {r['address']}  {r['name']}: {'; '.join(r['flags'])}")
    if result["stale_force_active"]:
        print(f"\n{STALE_FORCE_ACTIVE} ({len(result['stale_force_active'])}):")
        for r in result["stale_force_active"][:limit]:
            print(f"  {r['file']}: {r['name']}")


def print_tree(result: dict) -> None:
    print(f"Source quality at {result['revision']}: {result['files']} files, debt {result['total']:,}")
    for title, rows in _grouped(result["categories"] + result["ownership"]):
        print(title)
        for r in rows:
            print(f"  {r['count']:>8,}  {r['name']} ({r['example']})")
    if result["worst_files"]:
        print("Most debt:")
        for f in result["worst_files"]:
            print(f"  {f['count']:>8,}  {f['path']}")


def default_base(repo: Repo) -> str:
    for ref in ("upstream/master", "origin/master", "master"):
        if repo.exists(ref):
            return repo.git("merge-base", "HEAD", ref).decode().strip() or ref
    raise SystemExit("no master branch found: pass --base REV")


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--base", help="revision to compare against (default: where HEAD branched from master)")
    parser.add_argument("--head", default=WORKTREE, help="revision to measure (default: the working tree)")
    parser.add_argument("--tree", nargs="?", const=WORKTREE, metavar="REV",
                        help="whole-tree counts at REV (default: the working tree) instead of a comparison")
    parser.add_argument("--git-dir", help="read revisions from this git directory (CI); needs --base and --head")
    parser.add_argument("--json", type=Path, metavar="PATH", help="also write the result to PATH as JSON")
    parser.add_argument("--limit", type=int, default=200, help="most findings to list per section")
    parser.add_argument("--top", type=int, default=15, help="worst files to list with --tree")
    args = parser.parse_args()
    repo = Repo(args.git_dir)
    if args.git_dir and (args.tree == WORKTREE if args.tree else args.head == WORKTREE or not args.base):
        parser.error("--git-dir reads revisions only: pass --base and --head, or --tree REV")

    if args.tree:
        result = tree_report(repo, args.tree, args.top)
        print_tree(result)
    else:
        base = args.base or default_base(repo)
        for rev in (base, args.head):
            if rev != WORKTREE and not repo.exists(rev):
                parser.error(f"unknown revision {rev}")
        result = compare(repo, base, args.head)
        print_compare(result, args.limit)
    if args.json:
        args.json.parent.mkdir(parents=True, exist_ok=True)
        args.json.write_text(json.dumps(result, indent=1) + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main())
