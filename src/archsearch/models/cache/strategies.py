"""Pure cache decisions; cache residency and eviction are runtime responsibilities.

These strategies operate on exact requested byte ranges, without cache lines.
"""

from dataclasses import dataclass
from typing import Callable

from archsearch.validation import require


@dataclass(frozen=True)
class CacheAction:
    fetch: bool = False
    allocate: bool = False
    dirty: bool = False
    forward_write: bool = False
    invalidate: bool = False


@dataclass(frozen=True)
class CachePolicy:
    name: str
    phase: str
    family: str
    decide: Callable[[str], CacheAction]


def writeback_hit(access):
    require(access in ("read", "write"), "unsupported cache access")
    return CacheAction(dirty=access == "write")


def allocate_miss(access):
    require(access in ("read", "write"), "unsupported cache access")
    # Full overwrite of the requested interval needs no read-for-ownership in
    # this non-coherent, byte-range model. Partial intervals remain distinct.
    return CacheAction(fetch=access == "read", allocate=True, dirty=access == "write")


def writethrough_hit(access):
    require(access in ("read", "write"), "unsupported cache access")
    return CacheAction(forward_write=access == "write", invalidate=access == "write")


def writethrough_miss(access):
    require(access in ("read", "write"), "unsupported cache access")
    return CacheAction(
        fetch=access == "read",
        allocate=access == "read",
        forward_write=access == "write",
        invalidate=access == "write",
    )


class CachePolicies:
    def __init__(self):
        self._policies = {}

    def register(self, policy):
        require(policy.name not in self._policies, f"duplicate cache policy: {policy.name}")
        require(policy.phase in ("hit", "miss") and callable(policy.decide), "invalid cache policy")
        self._policies[policy.name] = policy

    def pair(self, hit, miss):
        require(hit in self._policies and miss in self._policies, f"unknown cache policy: {hit}, {miss}")
        a, b = self._policies[hit], self._policies[miss]
        require(
            a.phase == "hit" and b.phase == "miss" and a.family == b.family, "incompatible cache policy pair"
        )
        return a, b


def default_policies():
    registry = CachePolicies()
    registry.register(CachePolicy("writeback_hit", "hit", "byte_writeback", writeback_hit))
    registry.register(CachePolicy("allocate_miss", "miss", "byte_writeback", allocate_miss))
    registry.register(CachePolicy("writethrough_hit", "hit", "byte_writethrough", writethrough_hit))
    registry.register(CachePolicy("writethrough_miss", "miss", "byte_writethrough", writethrough_miss))
    return registry
