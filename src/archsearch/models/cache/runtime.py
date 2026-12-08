"""Whole-tile read allocation and write-through/no-write-allocate semantics."""

from collections import defaultdict

from archsearch.models.cache import create_cache
from archsearch.workload.regions import BoxMap


class CacheRuntime:
    def __init__(self, plan):
        self.caches = {
            endpoint: create_cache(policy, plan["selected_capacities"][endpoint])
            for endpoint, policy in plan.get("cache_models", {}).items()
        }
        self.versions = defaultdict(int)
        self.pending = {}
        self.regions = plan.get("data_regions", {})
        self.registered = {}
        self.geometry = {}

    def invalidate(self, identities, regions):
        affected = set(identities)
        for identity in identities:
            info = regions.get(identity)
            if info is not None and info["tensor"] in self.geometry:
                for _, aliases in self.geometry[info["tensor"]].overlaps(tuple(map(tuple, info["bounds"]))):
                    affected.update(aliases)
        for identity in affected:
            self.versions[identity] += 1
            for cache in self.caches.values():
                cache.invalidate(identity)

    def begin(self, task):
        self.invalidate(task["writes"], task.get("regions", self.regions))
        if task["kind"] != "transfer" or task["access"] != "read":
            return 0
        identity = task["reads"][0]
        info = task.get("regions", self.regions).get(identity)
        if self.caches and info is not None and identity not in self.registered:
            self.registered[identity] = info
            bucket = self.geometry.setdefault(info["tensor"], BoxMap())
            box = tuple(map(tuple, info["bounds"]))
            bucket.put(box, bucket.values.get(box, set()) | {identity})
        cut = 0
        path = task["potential_path"]
        for index in range(len(path) - 2, 0, -1):
            cache = self.caches.get(path[index])
            if cache is not None and cache.lookup(identity):
                cut = index
                break
        self.pending[task["id"]] = (identity, self.versions[identity], cut)
        return cut

    def complete(self, task):
        self.invalidate(task["writes"], task.get("regions", self.regions))
        pending = self.pending.pop(task["id"], None)
        if pending is None:
            return
        identity, version, cut = pending
        if self.versions[identity] != version:
            return  # A later write must not be overwritten by an older in-flight fill.
        for endpoint in task["potential_path"][max(1, cut) : -1]:
            if endpoint in self.caches:
                self.caches[endpoint].fill(identity, task["bytes"])

    def report(self):
        return {endpoint: cache.report() for endpoint, cache in self.caches.items()}
