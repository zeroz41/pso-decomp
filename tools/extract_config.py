"""The `extract` entries of a decomp-toolkit config.yml.

configure.py, sym_sync.py and source_quality.py read the entries through this
module so they agree on what an entry is: the top-level keys of each item of
the `extract:` list, each with its value on the same line. Nested values (such
as a custom_data mapping) are skipped.
"""

from __future__ import annotations

import re
from typing import Dict, List, Tuple

# key -> (line index in the text, value without quotes)
Entry = Dict[str, Tuple[int, str]]

_ITEM = re.compile(r"([ \t]*)-([ \t]+|$)(.*)")
_KEY = re.compile(r"([ \t]*)(\w+):[ \t]*(\"[^\"]*\"|'[^']*'|[^#\s]*)")


def extract_entries(text: str) -> List[Entry]:
    """Raises ValueError for an entry written in a form this parser does not read."""
    entries: List[Entry] = []
    lines = text.split("\n")
    start = next((i for i, l in enumerate(lines) if re.fullmatch(r"extract:[ \t]*(?:#.*)?", l)), None)
    if start is None:
        return entries
    dash = column = None
    for i in range(start + 1, len(lines)):
        line = lines[i]
        if line.strip() and not line.startswith((" ", "\t", "#")) and not _ITEM.fullmatch(line):
            break  # the next top-level key
        item = _ITEM.fullmatch(line)
        if item and (dash is None or len(item[1]) == dash):
            if not item[3] or item[3].startswith("{"):
                raise ValueError(f"line {i + 1}: write each extract entry as `- symbol: ...` and its keys below")
            dash, column = len(item[1]), len(item[1]) + 1 + len(item[2])
            entries.append({})
            line = " " * column + item[3]
        key = _KEY.match(line)
        if entries and key and len(key[1]) == column and key[3]:
            entries[-1][key[2]] = (i, key[3].strip("\"'"))
    return entries


def extract_values(text: str) -> List[Dict[str, str]]:
    """The entries as plain key -> value mappings."""
    return [{k: v for k, (_, v) in e.items()} for e in extract_entries(text)]
