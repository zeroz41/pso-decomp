# tools/lint

Report-only checks for source and config (`run.py`), and the clang-format style game code follows (`format.py`).
Nothing here takes part in the build.

```
python3 tools/lint/run.py                        # every rule, every version under config/
python3 tools/lint/run.py --base origin/master   # only new findings; exit 1 if any, 2 if BASE or git is missing
python3 tools/lint/run.py --list
```

`--base` compares the working tree as it is (uncommitted and untracked files included) with the commit. With
`--head REF` it checks that commit instead of the working tree, `--git-dir DIR` reads both commits from another
(bare) repository and `--json PATH` writes the per-rule totals and the new findings: CI's pull request comment runs
master's copy of the lint that way over the pull request's merge commit and shows the result, which never fails a
pull request.

A rule must only read files. A clean lint run says nothing about the match: fix findings in ordinary commits and check
them with `tools/check_pr.py`, because edits that look harmless (a header union, a moved declaration) can change the
DOL or stop a unit linking.

Adding a rule: a module in `rules/` with `SUMMARY` and `check(tree) -> [Finding]` (`rules/common.py`), registered in
`rules/__init__.py`. Use `tree.read(path)` / `tree.listdir(path)` so `--base` can run it on another commit, and give
each finding an `ident` that does not contain a line number.

| Rule | Checks |
|---|---|
| `config_duplicate_keys` | a key repeated in one `configure.py` dict literal: Python keeps only the last, so a unit listed twice in `GAME_EXCEPTIONS` silently loses its first setting (merge both into one dict) |
| `force_active` | names in a module's `force_active:` list that its `symbols.txt` no longer has (left behind by renames); also list lines it cannot read and a symbols file it cannot read. A stale address name gets a hint: the symbol at that address in that version (check it: a name can carry another version's address) |

`tools/sym_sync.py` (step 4 of `tools/check_pr.py`) reports unused `force_active` entries against the global symbols
of the linked US ELF; `force_active` reads only config and `symbols.txt`, so it needs no build and covers every version
under `config/`.

## Formatting

Game code (`src/pso`, `include/pso` and the shared top-level headers `include/*.h`, which library code includes too)
follows `clang-format.yml`; library and SDK sources and headers keep their own layout. CI's format job fails a pull
request whose game code is not formatted.

```
pip install clang-format==19.1.7       # the version the style is checked with: other releases format differently
python3 tools/lint/format.py            # format all game code in place
python3 tools/lint/format.py --check    # change nothing: list and diff what is not formatted, exit 1 if anything
python3 tools/lint/format.py FILE...    # only these files
```

`format.py` takes clang-format from `--clang-format`, `$CLANG_FORMAT` or `PATH`, and refuses any version but 19.1.7.
Editors can use the style directly: `clang-format --style=file:tools/lint/clang-format.yml`.

The style changes layout only: whitespace, line breaks, comments, long string literals split into adjacent
literals (which the compiler joins), and nested template closers written `> >` (C++03). Every other option that adds,
removes or reorders tokens is off, because each of those can change what the compiler builds. Formatting all game
code at bf6f8a3e30 changed 2,279 of 3,281 files, a second pass changed nothing, and all 1,774 objects stayed
identical apart from their debug sections (line numbers under `-sym on`), with the DOL OK.
Check a formatted change with `tools/check_pr.py` all the same.

A table that reads better as one row per entry than wrapped at 120 columns goes between `// clang-format off` and
`// clang-format on`; the record tables wider than 120 columns (69 of them) were wrapped that way before the tree was
formatted.

Each option below was tried on its own over the whole game tree, built, and every object compared:

| Option | Result |
|---|---|
| indentation, `ColumnLimit` 0/80/120, `BreakStringLiterals`, `AlignConsecutive*`, `PointerAlignment`, `IndentCaseLabels`, `IndentExternBlock`, `IndentPPDirectives` (around `#pragma` too), `MaxEmptyLinesToKeep: 0`, short functions/ifs/loops on one line, `InsertNewlineAtEOF`, `FixNamespaceComments` | objects identical |
| `InsertBraces`, `QualifierAlignment` | objects identical in this tree, but off: they add or move tokens. `InsertBraces` around an unbraced multi-statement macro changes what the `if` covers |
| `RemoveBracesLLVM` | **changes code**: drops the braces around multi-statement macros (`if (x) { BIND(2) }` in TObjGrass.cpp) |
| `RemoveSemicolon` | **changes code**: the `;` after recv_room_info, followed by the `#pragma push` / `scheduling off` block, decides whether TMenuList's generated copy constructor is compiled before or after the pragma (TProtocol.cpp; recv_text_list has the same shape) |
| `RemoveParentheses` (`MultipleParentheses`, `ReturnStatement`) | does not compile: strips the parentheses of comma expressions passed as one argument (TLobby.cpp, TNeedleShoot.cpp) |
| `SortIncludes` (either case), `IncludeBlocks: Regroup`, stock `BasedOnStyle: LLVM` | does not compile: 14-18 units have headers that need another header first; every unit that still compiles is identical |
| `IntegerLiteralSeparator` | does not compile (C++14 digit separators) |
| `Standard: Latest`, `SortUsingDeclarations`, `NamespaceIndentation` | no change in this tree (the tree has one using-declaration); `SortUsingDeclarations` is off all the same, since it reorders declarations |

Chosen to keep the diff small: 120 columns (`ColumnLimit: 0` keeps hand breaks but lays out every wrapped list one
item per line, a bigger diff), spaces inside braced lists (`{ 1, 2 }`, the more common spelling in the tree), and
`__declspec` / `ATTRIBUTE_ALIGN` named as attributes so a long declaration breaks before its initializer, not inside
`__declspec(section ".rodata")`.
