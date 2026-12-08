> Update: Cache/bandwidth composition and mutable writes now use [the simplified runtime](simple-cache-bandwidth.md). Earlier read-only/LRU-combination restrictions below are historical.

# Transaction-mode token bucket

A shared bandwidth pool can explicitly select `mode: transaction`:

```json
{
  "kind": "token_bucket",
  "units": {"llc_l2_0": "ce0", "llc_l2_1": "ce1"},
  "mode": "transaction",
  "burst_bytes": 4096,
  "initial_tokens_bytes": 4096,
  "cache_line_bytes": 128,
  "transaction_bytes": 32,
  "max_outstanding": 64,
  "response_latency_seconds": 0.0000001
}
```

Numbers above are examples, not PPU parameters. All four transaction parameters are required;
missing values do not select hardware defaults. Initial tokens default to a full bucket.
Existing configurations without mode remain tile approximations. Mode selection is in the report.

These parameters describe the access interface represented by this pool. They are currently
configured here explicitly, not inferred from connected Cache objects. Cache does not yet carry
line size or outstanding attributes. An interface with different endpoint properties needs separate
pools/configurations. This avoids choosing an ambiguous source or destination cache automatically.

Each whole data object is assumed line-aligned (the current DSL has no byte offsets). Transfer
size is rounded up to whole cache lines, then split into fixed-size transactions. This applies to
both read and write traffic as an explicit full-line traffic assumption, not read-modify-write or
coherence semantics. Line size must divide into transactions and the bucket must fit one transaction.
Oversized tiles work by multiple admissions, not unbounded credit debt.

Directional token buckets refill continuously at pool bandwidth; a shared total bucket additionally
constrains read+write traffic. Eligibility atomically requires enough tokens in every applicable
bucket and a free pool-wide outstanding slot. Arbitration is round-robin by downstream unit,
FIFO within each unit. Disabled units remain invalid. No token is reserved while waiting.

Tokens represent admission to the shared interface. A separately configured physical link then
services transaction bytes. Outstanding remains occupied through that service, link latency and
response_latency_seconds, and releases only on completion. Tokens are replenished by time and
are never returned on completion. Do not model the same physical service twice: pool rates are
an ingress limit, link rates are downstream wire limits; response latency must exclude both
already-modeled link service and link latency.

The event scheduler wakes on token eligibility or existing completion events, never polls cycles.
All transactions in a hop must complete before the next hop starts (store-and-forward tiles).
The report provides transaction count, charged bytes, peak/current outstanding, tokens and
per-transaction admission/service/completion trace. Runtime state is fresh for every simulation.

Limits: transactions are explicitly expanded, so memory/trace cost grows with transaction count;
use tile mode for very large architecture sweeps. At most one modeled pool per transaction hop
is currently accepted; multiple-pool atomic admission requires a later extension. Always-miss
cache and JSON-only generation restrictions of shared bandwidth models still apply.
