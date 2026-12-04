"""force_active: names in a module config's force_active list that no symbol in its symbols.txt has.

Also reported: force_active lines the rule cannot read (it takes one `- name` per line) and a config whose symbols file
it cannot read, since those leave names unchecked.

dtk passes force_active names to the linker so linked units keep functions nothing references. A name that no
longer exists keeps nothing: after a rename, the function it was meant to keep can be dead-stripped. When the stale
name carries an address (sub_802FF170, data_805D53CC, ...), the finding names the symbol now at that address in that
version (a name can carry another version's address: check the hint).

tools/sym_sync.py (run by tools/check_pr.py) reports the same entries against the global symbols of the linked US ELF.
This rule reads only config and symbols.txt, so it needs no build and covers every version under config/.
"""
import re

from .common import Finding, read_symbols

SUMMARY = "force_active names missing from the module's symbols.txt"

# A list item at any indent with an optional trailing " # comment": "- 'name'", '- "name"' (no escapes) or "- name"
# (a plain YAML scalar: it cannot start with an indicator such as @, & or |).
ENTRY_RE = re.compile(
    r"""^\s*-\s+(?:'([^'\s]+)'|"([^"\s\\]+)"|([^"'\s:\[\]{}#*&!|>@`%,][^"'\s:\[\]{}]*))(?:\s+#.*)?\s*$"""
)
EMPTY_LIST_RE = re.compile(r"^(?:\[\s*\]|~|null|Null|NULL)?$")
# An address name at the end of the stale name, alone or after a class prefix (TAdMultiSaveGC__sub_802FF170).
ADDR_RE = re.compile(r"(?:^|_)(?:sub|data|fn|lbl|func|jumptable)_([0-9A-Fa-f]{8})$")
KEY_RE = re.compile(r"""^["']?force_active["']?\s*:(.*)$""")
SYMBOLS_KEY_RE = re.compile(r"""^symbols:\s+(?:"([^"]*)"|'([^']*)'|([^"'\s]\S*?))(?:\s+#.*)?\s*$""")


def _modules(tree, version):
    """(config.yml path, its text) of config/<version>/ and of each subdirectory that has a config.yml."""
    out = []
    for d in [f"config/{version}"] + [f"config/{version}/{n}" for n in tree.listdir(f"config/{version}")]:
        text = tree.read(f"{d}/config.yml")
        if text is not None:
            out.append((f"{d}/config.yml", text))
    return out


def _force_active(lines):
    """(line number, name) of each entry of the top-level force_active list; name None for a line it cannot read."""
    in_list = False
    for n, line in enumerate(lines, 1):
        key = KEY_RE.match(line)
        if key:
            in_list = True
            rest = re.split(r"\s#", key.group(1), maxsplit=1)[0].strip()
            if not EMPTY_LIST_RE.match(rest):
                yield n, None  # a flow-style list ([a, b]) on the key line
            continue
        if not in_list or not line.strip() or line.lstrip().startswith("#"):
            continue
        m = ENTRY_RE.match(line)
        if m:
            yield n, next(g for g in m.groups() if g is not None)
        elif line[0].isspace():
            yield n, None
        else:
            in_list = False  # the next top-level key


def check(tree):
    findings = []
    for version in tree.versions():
        for cfg_path, cfg in _modules(tree, version):
            lines = cfg.splitlines()
            sym_path = next((next(g for g in m.groups() if g is not None) for m in map(SYMBOLS_KEY_RE.match, lines)
                             if m), None)
            entries = list(_force_active(lines))
            syms = tree.read(sym_path) if sym_path else None
            for n, name in entries:
                if name is None:
                    msg = "cannot read this force_active line; write one `- name` per line"
                    findings.append(Finding("force_active", cfg_path, n, msg, f"unreadable:{lines[n - 1].strip()}"))
            entries = [(n, name) for n, name in entries if name is not None]
            if syms is None:
                if entries:
                    where = sym_path or "no readable symbols: key"
                    msg = f"cannot read the symbols file ({where}): force_active not checked"
                    findings.append(Finding("force_active", cfg_path, entries[0][0], msg, "no-symbols"))
                continue
            by_name, by_addr = read_symbols(syms)
            for n, name in entries:
                if name in by_name:
                    continue
                msg = f"force_active name {name} is not in {sym_path}"
                a = ADDR_RE.search(name)
                if a and int(a.group(1), 16) in by_addr:
                    msg += f" ({version} symbol at its address: {', '.join(by_addr[int(a.group(1), 16)])})"
                findings.append(Finding("force_active", cfg_path, n, msg, name))
    return findings
