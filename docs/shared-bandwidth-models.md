# Shared bandwidth models

Configure [storage bandwidth ports](storage-bandwidth-ports.md) on the storage component.
Links retain directional bandwidth and latency. The port caps aggregate throughput.
All policies use the same event engine.

```json
{
  "ports": {
    "cores": {
      "links": ["llc_l2_0", "llc_l2_1"],
      "bandwidth": 1000000000,
      "policy": "static",
      "parameters": {"units": {"llc_l2_0": "ce0", "llc_l2_1": "ce1"}}
    }
  }
}
```

The optional units map overrides inferred peer groups. Multiple links to one unit share its allocation.
For storage `llc`, mapping can specify `active_units: {"llc:cores": ["ce0", "ce1"]}`.
Omission enables all configured units.

- per_request divides bandwidth equally among active requests.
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
Latency follows byte service without holding bandwidth. See [cache composition](simple-cache-bandwidth.md).
C++ API v2 supports per_request. Use JSON instances for other policies.

Transaction mode is now available; see [transaction-token-bucket.md](transaction-token-bucket.md). The earlier aggregate admission description applies only to tile mode.
