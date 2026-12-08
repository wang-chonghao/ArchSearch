# Simplified cache + bandwidth runtime

The selected runtime contract is whole-tile read allocation with LRU, write-through and
no-write-allocate. Dirty data, writeback traffic, flush, coherence protocols and subranges
are intentionally not modeled. Existing hit_policy/miss_policy architecture metadata is
preserved, but this simplified simulator does not execute its writeback decisions.
Reports explicitly state the effective policy.

Reads look up the source workload data ID, searching from the nearest cache upstream.
A hit skips all upstream hops including token admission, physical byte service, latency and
outstanding usage. A miss takes the full route. At transfer completion caches at/after the
serving level receive the whole tile; oversize tiles bypass storage. LRU eviction is free.

Writes always traverse the explicit mapped path and invalidate the destination workload ID
in all modeled caches, even when the write path bypasses a cache. They never allocate a new
cache entry. Compute writes also invalidate their output IDs. Begin/end invalidation plus a
small internal generation counter prevent older pending read fills from restoring stale data.
This counter is runtime bookkeeping, not a workload-visible versioning protocol.

Data ID is the identity: a read of memory object A and a later write to memory object A refer
to the same cached data. Copy destination B remains a distinct object; equal size does not
imply aliasing. Existing DSL hazard validation still requires dependencies for conflicting
accesses. Concurrent cold reads may independently miss; no MSHR coalescing is modeled.

LRU now composes with static, dynamic, tile-token and transaction-token bandwidth models.
Cache states are independent per simulation. Shared caches are not globally locked, so different
requests can compete for bandwidth. A hit is resolved at task submission and retains its serving
snapshot for that transfer. This is a tile-level approximation, not cache-line arbitration.

Transaction-token traffic may round up to lines while LRU capacity remains logical tile bytes.
Only the selected bandwidth interface performs that rounding. Existing store-and-forward,
line-aligned object and single-modeled-pool-per-transaction-hop limits remain.

Regression: tests/unit/test_cache_bandwidth.py verifies miss -> hit -> write-through -> miss
for all four modes, traffic bytes, token transaction counts, and repeat-run isolation.
The combined engine reports per-resource bytes, not the original engine's utilization estimate.
JSON execution is supported; native API v2 policy export restrictions remain unchanged.
