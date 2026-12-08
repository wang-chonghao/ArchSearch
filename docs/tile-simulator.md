# Tile simulator first implementation

The shared Python event engine consumes the validated architecture/workload mapping plan.
`Simulator(instance).run(workload_dict, mapping_dict)` returns seconds, resource utilization,
per-resource bytes, static reservations, a resource/critical-path lower bound and a timeline.

CLI:

```powershell
$env:PYTHONPATH="E:/ArchSearch/src"
python simulators/run.py run --instance architecture_instances/ppu15 --workload workload.py --mapping mapping.json --output outputs/result.json
python scripts/simulation_examples.py
```

Python workload files expose `make_workload()` returning the existing workload.v1 dictionary.
Only execute trusted Python workloads. JSON workloads remain supported.
The example script uses synthetic architecture parameters and produces single tile,
two buffered tiles on one compute unit, and two compute-unit cases in
`outputs/simulation-examples/index.html`. This standalone HTML includes all reports and bars.

## Execution contract

- Compute service is work / operation-specific throughput, validated in FLOP/s or element_op/s.
- Each link hop occupies its directional budget for bytes/bandwidth + latency. Shared read/write
  budgets and shared link pools serialize competitors. Different independent resources overlap.
- Multi-hop routes are store-and-forward. All caches on a route are treated as full misses;
  replacement policies and write-back effects are not executed.
- Completion dependencies gate execution; async submission does not block the stream. Sync
  transfers and waits retain the existing DSL completion semantics. Ready tasks use declaration
  order at each event. There is no cycle polling.
- Compute operands are assumed resident. Storage component bandwidth and latency are not charged:
  this version models compute throughput and explicit link service, not implicit operand traffic.
- Capacity is conservatively reserved for all data objects for the whole workload, plus one tile
  at each intermediate cache for every transfer. No allocation reuse, spilling or eviction.
- Event and trace storage currently scale with the explicit DAG. Lazy repeated templates and
  a compact streaming output remain future work; large workloads should not yet be expanded.
- The resource lower bound includes modeled latency/service and critical-path constraints. It is
  not yet the classical FLOP/byte roofline result. Hardware calibration is not claimed.

The PPU architecture can be loaded, but an explicit legal workload mapping is required. Unknown
or missing physical connections are not synthesized. Register schema simplification discussed
previously is not part of this simulator change.
