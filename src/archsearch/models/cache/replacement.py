"""Whole-object, byte-capacity cache models; no cache-line inference."""

from collections import OrderedDict

from archsearch.validation import require


class TileCache:
    def __init__(self, capacity, policy):
        require(policy in ("always_miss", "lru"), "unknown replacement policy")
        require(isinstance(capacity, int) and capacity >= 0, "invalid cache capacity")
        self.capacity, self.policy = capacity, policy
        self.entries = OrderedDict()
        self.used = self.hits = self.misses = self.evictions = 0

    def lookup(self, identity):
        hit = identity in self.entries and self.policy == "lru"
        if hit:
            self.entries.move_to_end(identity)
            self.hits += 1
        else:
            self.misses += 1
        return hit

    def fill(self, identity, size):
        require(isinstance(size, int) and size > 0, "invalid tile size")
        if self.policy == "always_miss" or size > self.capacity:
            return
        if identity in self.entries:
            require(self.entries[identity] == size, "cache identity changed size")
            self.entries.move_to_end(identity)
            return
        victims = []
        while self.used + size > self.capacity:
            victim, removed = self.entries.popitem(last=False)
            victims.append(victim)
            self.used -= removed
            self.evictions += 1
        self.entries[identity] = size
        self.used += size
        return victims

    def invalidate(self, identity):
        size = self.entries.pop(identity, None)
        if size is not None:
            self.used -= size

    def report(self):
        return {
            "policy": self.policy,
            "hits": self.hits,
            "misses": self.misses,
            "evictions": self.evictions,
            "resident_bytes": self.used,
        }


def create_cache(policy, capacity):
    return TileCache(capacity, policy)
