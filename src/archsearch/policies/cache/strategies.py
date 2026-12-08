"""Compatibility imports; implementations live in models.cache."""

from archsearch.models.cache.strategies import (
    CacheAction,
    CachePolicies,
    CachePolicy,
    allocate_miss,
    default_policies,
    writeback_hit,
    writethrough_hit,
    writethrough_miss,
)

__all__ = [
    "CacheAction",
    "CachePolicy",
    "CachePolicies",
    "default_policies",
    "writeback_hit",
    "allocate_miss",
    "writethrough_hit",
    "writethrough_miss",
]
