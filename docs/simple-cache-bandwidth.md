# Cache and bandwidth integration

The current [cache model](cache-models.md) defines per-cache write and allocation policies.
The default write path forwards stores and invalidates cached aliases. Explicit write-back
and write-through policies can retain an updated tile. Reads, allocation fetches and dirty
evictions use the same event scheduler and bandwidth resources.

Transaction-token traffic may round up to lines while LRU capacity remains logical tile bytes.
Only the selected bandwidth interface performs that rounding. Existing store-and-forward,
line-aligned object and single-modeled-pool-per-transaction-hop limits remain.
