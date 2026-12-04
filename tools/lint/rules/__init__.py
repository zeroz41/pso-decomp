"""Lint rules. Each module defines SUMMARY and check(tree) -> list of Finding; register it in RULES."""
from . import force_active

RULES = {
    "force_active": force_active,
}
