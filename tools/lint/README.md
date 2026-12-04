# tools/lint

Report-only checks for source and config. Nothing here edits a file or takes part in the build.

```
python3 tools/lint/run.py                        # every rule, every version under config/
python3 tools/lint/run.py --base origin/master   # only new findings; exit 1 if any, 2 if BASE or git is missing
python3 tools/lint/run.py --list
```

`--base` compares the working tree as it is (uncommitted and untracked files included) with the commit.

A rule must only read files. A clean lint run says nothing about the match: fix findings in ordinary commits and check
them with `tools/check_pr.py`, because edits that look harmless (a header union, a moved declaration) can change the
DOL or stop a unit linking.

Adding a rule: a module in `rules/` with `SUMMARY` and `check(tree) -> [Finding]` (`rules/common.py`), registered in
`rules/__init__.py`. Use `tree.read(path)` / `tree.listdir(path)` so `--base` can run it on another commit, and give
each finding an `ident` that does not contain a line number.

| Rule | Checks |
|---|---|
| `force_active` | names in a module's `force_active:` list that its `symbols.txt` no longer has (left behind by renames); also list lines it cannot read and a symbols file it cannot read. A stale address name gets a hint: the symbol at that address in that version (check it: a name can carry another version's address) |

`tools/sym_sync.py` (step 4 of `tools/check_pr.py`) reports unused `force_active` entries against the global symbols
of the linked US ELF; `force_active` reads only config and `symbols.txt`, so it needs no build and covers every version
under `config/`.
