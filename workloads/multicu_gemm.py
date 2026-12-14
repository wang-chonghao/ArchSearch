"""Compare static and runtime-dispatched GEMM on synthetic CU instances."""

import runpy
from pathlib import Path

from archsearch.architecture.model import Architecture


def make_workload():
    return runpy.run_path(str(Path(__file__).with_name("tiled_gemm.py")))["make_workload"]()


def setup(count=2, mode="dynamic", *, slow_first=False, shared_bandwidth=True, cached=False, max_resident_tasks=1):
    bw = dict(read=1e12, write=1e12, shared=True, total=1e12)
    components = [dict(id="dram", type="memory", capacity_bytes=1 << 30, bandwidth=bw)]
    if cached:
        components.extend(
            [
                dict(
                    id="llc",
                    type="cache",
                    capacity_bytes=65536,
                    bandwidth=bw,
                    hit_policy="writethrough_hit",
                    miss_policy="writethrough_miss",
                    replacement_policy="lru",
                ),
                dict(
                    id="dram_llc",
                    type="interconnect",
                    src="dram",
                    dst="llc",
                    bandwidth=bw,
                    latency_seconds=1e-9,
                ),
            ]
        )
    access, units, links = {}, {}, []
    for i in range(count):
        unit = f"cu{i}"
        compute = f"{unit}.matrix"
        buffer = f"{unit}.scratch"
        up = f"{unit}.load"
        down = f"{unit}.store"
        components.extend(
            [
                dict(id=buffer, type="buffer", capacity_bytes=65536, bandwidth=bw),
                dict(
                    id=compute,
                    type="compute",
                    operations={
                        "matmul.fp16": dict(rate=2e11 if slow_first and i == 0 else 2e12, unit="FLOP/s")
                    },
                ),
                dict(
                    id=up,
                    type="interconnect",
                    src="llc" if cached else "dram",
                    dst=buffer,
                    bandwidth=bw,
                    latency_seconds=1e-9,
                ),
                dict(
                    id=down, type="interconnect", src=buffer, dst="dram", bandwidth=bw, latency_seconds=1e-9
                ),
            ]
        )
        access[compute] = [buffer]
        units[unit] = dict(
            roles={"local": buffer, "tensor": compute},
            routes={"load": ["dram_llc", up] if cached else [up], "store": [down]},
        )
        links.extend([up, down])
    pools = []
    if shared_bandwidth:
        pools = [
            dict(
                id="memory_bus",
                links=links,
                bandwidth=bw,
                model=dict(kind="dynamic", units={link: link.split(".")[0] for link in links}),
            )
        ]
    architecture = Architecture.from_dict(
        dict(
            schema="archsearch.architecture.v1",
            id=f"synthetic_{count}cu",
            components=components,
            groups={u: dict(template="CU", parent=None, **({} if max_resident_tasks is None else {"max_resident_tasks": max_resident_tasks}),
                            members=list(v["roles"].values())) for u, v in units.items()},
            compute_access=access,
            shared_bandwidth=pools,
        )
    )
    mapping = dict(
        roles={"external": "dram"},
        routes={},
        parameters={"M": 64, "N": 32, "K": 32},
        dispatch=dict(mode=mode, units=units, tasks={"output_tiles": dict(candidates=list(units))}),
    )
    return architecture, mapping


if __name__ == "__main__":
    import argparse
    import json

    parser = argparse.ArgumentParser()
    parser.add_argument("--output", type=Path, default=Path("outputs/multicu_gemm"))
    args = parser.parse_args()
    args.output.mkdir(parents=True, exist_ok=True)
    summary = []
    for count in (1, 2, 4):
        for mode in ("static", "dynamic"):
            architecture, mapping = setup(count, mode)
            compiled = make_workload().compile(architecture, mapping)
            result = compiled.run(timeline=args.output / f"{mode}_{count}cu.html")
            (args.output / f"{mode}_{count}cu.json").write_text(
                json.dumps(result, indent=2) + "\n", encoding="utf-8"
            )
            summary.append(
                dict(
                    cus=count,
                    mode=mode,
                    seconds=result["seconds"],
                    work=result["work"],
                    assignments=[r["unit"] for r in result["dispatches"]],
                )
            )
    (args.output / "summary.json").write_text(json.dumps(summary, indent=2) + "\n", encoding="utf-8")
    print(json.dumps(summary, indent=2))
