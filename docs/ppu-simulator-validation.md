# PPU simulator structural validation

Run `python scripts/validate_ppu_simulation.py` with src on PYTHONPATH.
Outputs are in outputs/ppu-simulation-validation: source architecture variants, workload/mapping
JSON, simulation reports, and standalone index.html with embedded timelines and full reports.
Each candidate passes through generate -> manifest-validated ArchitectureInstance.load ->
Simulator.run. The canonical PPU instance is not modified.

Matmul: M=128, N=64, K=96, FP16 inputs, FP32 output; two async HBM->LLC->L2->TSM loads,
then CUBE work of 1,572,864 FLOP. No output drain is included. Vector: two dependent 4096-element
FP32 FMA tasks with pre-resident register data, total 8192 element_op. These are Python-authored
workloads, not TileLang adaptor imports.

Baseline matmul: 0.2753723077 us; tensor throughput doubled: 0.2015261538 us;
load link rates halved: 0.4030523077 us. Pre-resident vector: 0.0492307692 us.
LRU + dynamic shared bandwidth matmul: 0.2846030769 us (cold cache).
Different scheduling policies can alter overlap, so that last value is not a claim that LRU
slows hardware. There is no warm reuse in this one-tile case.

Known scope: current runtime charges link bandwidth/latency and compute throughput only.
PPU storage port service/latency is present in the architecture but is not charged. The
register transfer topology is missing, so vector input loading cannot be validated yet.
These are structural/sensitivity results, not hardware-calibrated predictions.

All Simulator.run results now use a shared report normalizer: seconds/microseconds, work,
resources, caches, bandwidth models/allocations, transaction controllers, and trace. Resource
utilization means the union of modeled occupancy intervals divided by makespan, not achieved
bandwidth divided by peak. A missing validated resource lower bound is null, not zero. Classical
roofline is not implemented by this change.
