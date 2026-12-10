"""Lint rules. Each module defines SUMMARY and check(tree) -> list of Finding; register it in RULES."""
from . import config_duplicate_keys, force_active

RULES = {
    "config_duplicate_keys": config_duplicate_keys,
    "force_active": force_active,
}
