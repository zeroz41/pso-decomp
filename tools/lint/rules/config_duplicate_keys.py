"""config_duplicate_keys: a dict literal in configure.py that names the same key twice.

Python keeps only the last value of a repeated key, without a warning. In GAME_EXCEPTIONS that silently drops a unit's
earlier setting: a unit given {"mw_version": "GC/2.0"} in one place and {"cflags": ...} in another builds with the
default compiler version, and its object no longer matches.

How to fix: merge the two entries into one dict for that unit ({"mw_version": ..., "cflags": ...}), keeping both
evidence comments.
"""
import ast

from .common import Finding

SUMMARY = "keys repeated in one configure.py dict literal (Python keeps only the last)"

PATH = "configure.py"


def check(tree):
    text = tree.read(PATH)
    if text is None:
        return []
    try:
        module = ast.parse(text)
    except SyntaxError as e:
        return [Finding("config_duplicate_keys", PATH, e.lineno or 0, f"cannot parse: {e.msg}", "syntax")]
    out = []
    for node in ast.walk(module):
        if not isinstance(node, ast.Dict):
            continue
        first = {}
        for k in node.keys:
            if not isinstance(k, ast.Constant) or not isinstance(k.value, str):
                continue
            if k.value in first:
                out.append(Finding("config_duplicate_keys", PATH, k.lineno,
                                   f"{k.value!r} repeats the key on line {first[k.value]}: only this entry is used;"
                                   " merge both into one dict", k.value))
            else:
                first[k.value] = k.lineno
    return out
