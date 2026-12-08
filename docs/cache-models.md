> Update: Cache/bandwidth composition and mutable writes now use [the simplified runtime](simple-cache-bandwidth.md). Earlier read-only/LRU-combination restrictions below are historical.

# Cache models

Cache and BufferCache accept `replacement_policy: "always_miss" | "lru"`.
The default is always_miss, preserving existing predictions. Unknown names are rejected.
The hit_policy / miss_policy fields remain distinct access/write semantics.
LRU currently has no configurable parameters; capacity comes from the component or selected
BufferCache cache partition, so no redundant params dictionary is needed.

Implementations live under src/archsearch/models/cache. Old policies/cache imports are
compatibility re-exports only. Architecture stores names, mapping carries names and capacities,
and every simulate() invocation creates independent runtime model objects.

LRU is whole-data-object, byte-capacity, fully associative replacement. Identity is the source
workload data ID, not a task ID. The current runtime supports immutable-source reads only;
write routes or mutable sources through LRU are rejected rather than approximated silently.
Oversized tiles bypass allocation; zero-size cache partitions always miss.

Lookup proceeds from the nearest cache toward memory. A hit removes upstream link stages;
remaining links retain service and latency costs. Fill occurs at transfer completion. All LRU
caches on the route are locked from submission until completion, providing conservative ordered
access without pending-fill hits or eviction races. Replacement order follows this serialized
execution. The cache report includes hits, misses, evictions and resident bytes. Skipped upstream
caches are not counted as lookups. Runtime writeback, dirty eviction, coherence, per-hop early
fill and MSHRs are not implemented.

JSON architecture instances preserve this property. The existing native C++ API v2 cannot
encode replacement policy: native generation explicitly rejects lru instead of dropping it.
Existing always_miss native instances remain valid. Updating the native ABI is separate work.

Run tests: python -m unittest tests.unit.test_cache_models
