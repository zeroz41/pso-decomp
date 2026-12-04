import re
from dataclasses import dataclass


@dataclass
class Finding:
    rule: str
    path: str
    line: int
    message: str
    ident: str  # stable across unrelated edits (no line number): used to compare against a base commit

    def key(self):
        return (self.rule, self.path, self.ident)

    def __str__(self):
        return f"{self.path}:{self.line}: [{self.rule}] {self.message}"


# Same shape as tools/sym_sync.py: the section may lack its dot (extab, extabindex).
SYMBOL_RE = re.compile(r"^(\S+) = (\.?\w+):0x([0-9A-Fa-f]+);")


def read_symbols(text):
    """symbols.txt -> ({name: address}, {address: [names]})."""
    by_name, by_addr = {}, {}
    for line in text.splitlines():
        m = SYMBOL_RE.match(line)
        if m:
            name, addr = m.group(1), int(m.group(3), 16)
            by_name[name] = addr
            by_addr.setdefault(addr, []).append(name)
    return by_name, by_addr
