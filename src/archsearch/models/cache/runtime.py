"""Per-run tile residency, versioned fills and write-back traffic."""
from collections import Counter, defaultdict
from math import prod

from archsearch.models.cache import create_cache
from archsearch.models.cache.write_policy import DEFAULT_WRITE, DEFAULT_ALLOCATE, decide_write
from archsearch.validation import require
from archsearch.workload.regions import BoxMap


class CacheRuntime:
    def __init__(self, plan):
        self.caches = {
            endpoint: create_cache(policy, plan["selected_capacities"][endpoint])
            for endpoint, policy in plan.get("cache_models", {}).items()
        }
        self.options = plan.get("cache_writes", {})
        self.fetch_paths = plan.get("cache_fetch_paths", {})
        self.versions = defaultdict(int)
        self.pending = {}
        self.regions = plan.get("data_regions", {})
        self.registered = {}
        self.geometry = {}
        self.dirty = defaultdict(dict)
        self.stats = defaultdict(Counter)
        self.before = []
        self.after = []
        self.inflight = {}
        self.held = defaultdict(set)

    def blocked(self, task):
        if not self.inflight or task["kind"] != "transfer":
            return False
        data = task["reads" if task["access"] == "read" else "writes"][0]
        identity, _ = self.tile(task, data)
        return identity in self.inflight

    def hold(self, task_id, identity):
        self.inflight[identity] = task_id
        self.held[task_id].add(identity)

    def release(self, task_id):
        for identity in self.held.pop(task_id, ()):
            del self.inflight[identity]

    def tile(self, task, identity):
        info = task.get("regions", self.regions).get(identity)
        size = task["bytes"]
        if info is not None:
            box = tuple(map(tuple, info["bounds"]))
            if "cache_tile_shape" in info:
                bounds = []
                for (a, b), width, extent in zip(box, info["cache_tile_shape"], info["tensor_shape"]):
                    start = a // width * width
                    stop = min(start + width, extent)
                    require(b <= stop, "access crosses cache tiles; split the transfer at tile boundaries")
                    bounds.append((start, stop))
                size = size * prod(b-a for a, b in bounds) // prod(b-a for a, b in box)
                box = tuple(bounds)
                identity = (info["tensor"], box)
            if identity not in self.registered:
                self.registered[identity] = info
                bucket = self.geometry.setdefault(info["tensor"], BoxMap())
                bucket.put(box, bucket.values.get(box, set()) | {identity})
        return identity, size

    def invalidate(self, identities, regions):
        affected = set(identities)
        for identity in identities:
            info = regions.get(identity)
            if info is not None and info["tensor"] in self.geometry:
                for _, aliases in self.geometry[info["tensor"]].overlaps(tuple(map(tuple, info["bounds"]))):
                    affected.update(aliases)
        for identity in affected:
            self.versions[identity] += 1
            for endpoint, cache in self.caches.items():
                if identity in self.dirty[endpoint]:
                    # An overlapping subrange must never silently discard unwritten bytes.
                    for key in identities:
                        info = regions.get(key)
                        if info and identity != key:
                            old = identity[1] if isinstance(identity, tuple) else self.registered[identity]["bounds"]
                            require(all(a <= c and d <= b for (a,b),(c,d) in zip(info["bounds"], old)),
                                    "partial overwrite of a dirty tile requires a mapped cache write")
                    self.dirty[endpoint].pop(identity)
                cache.invalidate(identity)

    def fetch(self, path, index, key, size):
        links, latencies, constraints = [], {}, []
        for i in range(index + 1, len(path)):
            src, dst = path[i], path[i-1]
            edges = self.fetch_paths.get(src, {}).get(dst, [])
            require(len(edges) == 1, f"fetch_on_write requires one read link from {src} to {dst}")
            edge = edges[0]
            require(all(c["bandwidth"]["read"] > 0 for c in edge["constraints"]), "fetch needs read bandwidth")
            links.insert(0, edge["link"])
            latencies[edge["link"]] = edge["latency"]
            constraints.extend(edge["constraints"])
            if src in self.caches and self.caches[src].lookup(key):
                break
        self.before.append(dict(access="read", links=links, bytes=size,
                                link_latency_seconds=latencies, potential_constraints=constraints))
        self.stats[path[index]]["fetch_bytes"] += size

    def write(self, task, key, size, start=1):
        path = task["potential_path"]
        keep = []
        fetched = False
        for i in range(start, len(path)-1):
            endpoint = path[i]
            cache = self.caches[endpoint]
            hit = key in cache.entries
            self.stats[endpoint]["write_hits" if hit else "write_misses"] += 1
            retain, stop = decide_write(self.options.get(endpoint, {}), hit,
                                        cache.policy == "lru" and size <= cache.capacity)
            if retain:
                if not hit and task["bytes"] < size and not fetched:
                    self.fetch(path, i, key, size)
                    fetched = True
                keep.append((endpoint, i, stop))
            if stop:
                return i, keep
        return len(path)-1, keep

    def begin(self, task):
        self.before = []
        regions = task.get("regions", self.regions)
        if task["kind"] == "transfer" and task["access"] == "write" and self.caches:
            identity, size = self.tile(task, task["writes"][0])
            stop, keep = self.write(task, identity, size)
            # A mapped update merges with the current tile, preserving untouched bytes.
            for endpoint, _, _ in keep:
                self.dirty[endpoint].pop(identity, None)
            if size > task["bytes"] and keep:
                # Fetch-on-write has merged the previous version before ownership changes.
                for endpoint in task["potential_path"][1:-1]:
                    self.dirty[endpoint].pop(identity, None)
            self.invalidate(task["writes"], regions)
            if isinstance(identity, tuple):
                self.hold(task["id"], identity)
            self.pending[task["id"]] = (identity, self.versions[identity], size, keep)
            return stop if stop < len(task["links"]) else 0
        self.invalidate(task["writes"], regions)
        if task["kind"] != "transfer" or task["access"] != "read":
            return 0
        if not self.caches:
            return 0
        identity, size = self.tile(task, task["reads"][0])
        cut = 0
        path = task["potential_path"]
        for index in range(len(path) - 2, 0, -1):
            cache = self.caches.get(path[index])
            if cache is not None and cache.lookup(identity):
                cut = index
                break
        if not cut and any(identity in entries for entries in self.dirty.values()):
            raise ValueError("read bypasses a dirty cache; route through its current owner")
        keep = [(path[i], i, False) for i in range(cut+1, len(path)-1)
                if path[i] in self.caches and self.caches[path[i]].policy == "lru"
                and size <= self.caches[path[i]].capacity]
        if keep and size > task["bytes"]:
            # The upper path supplies the complete tile. The consumer receives only its slice.
            nearest = keep[-1][1]
            self.before.append(dict(access="read", bytes=size, links=task["links"][cut:nearest],
                                    link_latency_seconds=task["link_latency_seconds"],
                                    potential_constraints=task["potential_constraints"]))
            cut = nearest
        self.pending[task["id"]] = (identity, self.versions[identity], size, keep)
        return cut

    def fill(self, endpoint, identity, size, dirty_route=None):
        for victim in self.caches[endpoint].fill(identity, size) or ():
            route = self.dirty[endpoint].pop(victim, None)
            if route is None:
                continue
            self.stats[endpoint]["writebacks"] += 1
            self.stats[endpoint]["writeback_bytes"] += route["bytes"]
            stop, keep = self.write(route, victim, route["bytes"])
            self.after.append(dict(route, links=route["links"][:stop], victim=victim))
            self.commit(route, victim, route["bytes"], keep)
        if dirty_route is not None:
            self.dirty[endpoint][identity] = dirty_route

    def commit(self, task, identity, size, keep):
        for endpoint, i, dirty in keep:
            route = None
            if dirty:
                route = dict(access="write", bytes=size, links=task["links"][i:],
                             potential_path=task["potential_path"][i:],
                             link_latency_seconds=task["link_latency_seconds"],
                             potential_constraints=task["potential_constraints"])
            self.fill(endpoint, identity, size, route)

    def complete(self, task):
        self.after = []
        self.invalidate(task["writes"], task.get("regions", self.regions))
        pending = self.pending.pop(task["id"], None)
        if pending is not None:
            identity, version, size, keep = pending
            if task["access"] == "write" or self.versions[identity] == version:
                self.commit(task, identity, size, keep)
        for extra in self.after:
            self.hold(task["id"], extra["victim"])
        return self.after

    def report(self):
        result = {}
        for endpoint, cache in self.caches.items():
            options = self.options.get(endpoint, {})
            result[endpoint] = dict(cache.report(),
                write_policy=options.get("write_policy", DEFAULT_WRITE),
                write_allocate_policy=options.get("write_allocate_policy", DEFAULT_ALLOCATE),
                dirty_bytes=sum(r["bytes"] for r in self.dirty[endpoint].values()),
                **{k: self.stats[endpoint][k] for k in ("write_hits", "write_misses", "fetch_bytes",
                                                       "writebacks", "writeback_bytes")})
        return result
