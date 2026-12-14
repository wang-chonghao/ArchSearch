> Update: Cache/bandwidth composition and mutable writes now use [the simplified runtime](simple-cache-bandwidth.md). Earlier read-only/LRU-combination restrictions below are historical.

# Shared bandwidth models

Point-to-point links retain bandwidth and latency. Shared bandwidth pools optionally select
one of three models. New configurations should use [storage bandwidth ports](storage-bandwidth-ports.md).
All plans now use the same event engine; adding a policy does not switch unrelated timing rules.
A missing model uses the engine's default request sharing under aggregate bandwidth limits.

```json
{
  "id": "llc_ce",
  "links": ["llc_l2_0", "llc_l2_1"],
  "bandwidth": {"read": 1000000000, "write": 1000000000, "shared": true, "total": 1000000000},
  "model": {"kind": "static", "units": {"llc_l2_0": "ce0", "llc_l2_1": "ce1"}}
}
```

The units map explicitly identifies the downstream ownership unit for every link, including
reverse write links. Multiple links/requests with the same unit name do not create extra shares.
Group templates qualify both link references and unit names during expansion.
Mapping may specify `active_units: {"llc_ce": ["ce0", "ce1"]}`. Omission enables all configured
units, not just units with current requests. Unknown pools/units and requests from disabled units fail.

- static: total budget / enabled unit count throughout execution; concurrent requests within
  one unit share its allocation. Idle shares are not redistributed.
- dynamic: budget / currently requesting unit count; each unit divides its share among its
  current requests. Arrival/completion events recompute rates after accounting for bytes already
  served. There is no cycle polling. Link limits and read/write/combined limits also constrain rates.
  Unused shares caused by another bottleneck are not iteratively redistributed (not max-min filling).
- token_bucket: add `burst_bytes` and optional `initial_tokens_bytes` (default full).
  Read and write credits replenish independently at directional bandwidth, plus a shared total
  bucket when configured. Deterministic ready order reserves credit; physical links still serve
  the tile after credit admission. Large tiles aggregate sequential chunk-credit consumption,
  so size greater than burst does not deadlock. The first chunk is not streamed early: this is
  a conservative tile admission approximation, not packet/cycle exact reproduction.

Reference inspected: E:/superscalar/SuperScalarModel-main/TimingSim/memory/soc/RandomModelSoC.cpp,
UpdateCredit, Reset, SetCredit. It uses capped directional credits, initial full credit, request
size charging and separate delayed responses. ArchSearch uses continuous event time and byte
amounts, not its transaction-width rounding or periodic tick implementation.

Implementations: models/transfer/bandwidth.py; event integration: simulation/bandwidth_engine.py.
Every run owns its buckets and requests. Reports contain rate intervals and the selected models.
When using this engine, latency follows byte service without holding bandwidth. Caches currently
must use always_miss; LRU combination is explicitly rejected. Cache staging is still conservative.
JSON generation supports the model; C++ API v2 export explicitly rejects it instead of silently
losing the configuration. No hardware calibration is claimed.

The new engine report currently provides total time, event trace and bandwidth allocations;
resource utilization and classical roofline output are not yet unified with the original engine.

Transaction mode is now available; see [transaction-token-bucket.md](transaction-token-bucket.md). The earlier aggregate admission description applies only to tile mode.
