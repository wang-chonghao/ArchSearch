"""Run synthetic tile matmul examples and write a standalone timeline HTML."""

import json
from copy import deepcopy
from html import escape
from pathlib import Path

from archsearch.architecture.model import Architecture
from archsearch.dsl.model import Workload
from archsearch.mapping import build_plan
from archsearch.simulation.engine import simulate

ROOT = Path(__file__).resolve().parents[1]


def example(tiles, parallel):
    arch = json.loads((ROOT / "architectures/synthetic.json").read_text())
    for component in arch["components"]:
        if component["id"] in ("compute.vector0", "compute.special0"):
            component["operations"] = {"matmul.fp16": {"rate": 1e9, "unit": "FLOP/s"}}
    base = json.loads((ROOT / "mappings/async_vector.json").read_text())
    mapping = deepcopy(base)
    mapping.update(id="demo", workload="matmul", placements={}, bindings={})
    workload = {"schema": "archsearch.workload.v1", "id": "matmul", "data": [], "tasks": []}
    for tile in range(tiles):
        suffix = str(tile)
        for operand in ("a", "b"):
            source, target = operand + suffix, operand + suffix + "_local"
            for name, initialized, endpoint in (
                (source, True, "memory.main"),
                (target, False, "storage.local.buffer"),
            ):
                workload["data"].append({"id": name, "size_bytes": 1024, "initialized": initialized})
                mapping["placements"][name] = endpoint
            key = "load_" + source
            workload["tasks"].append(
                {
                    "id": key,
                    "kind": "transfer",
                    "stream": "copy",
                    "depends": [],
                    "src": source,
                    "dst": target,
                    "mode": "async",
                }
            )
            mapping["bindings"][key] = {"route": "load"}
        output = "c" + suffix
        workload["data"].append({"id": output, "size_bytes": 512, "initialized": False})
        mapping["placements"][output] = "storage.local.buffer"
        key = "gemm" + suffix
        workload["tasks"].append(
            {
                "id": key,
                "kind": "compute",
                "stream": "cu" + (suffix if parallel else "0"),
                "depends": ["load_a" + suffix, "load_b" + suffix],
                "reads": ["a" + suffix + "_local", "b" + suffix + "_local"],
                "writes": [output],
                "operation": "matmul.fp16",
                "work": 16384,
                "work_unit": "FLOP",
            }
        )
        mapping["bindings"][key] = {
            "component": "compute.special0" if parallel and tile else "compute.vector0"
        }
    return simulate(build_plan(Architecture.from_dict(arch), Workload.from_dict(workload), mapping))


def main():
    output = ROOT / "outputs/simulation-examples"
    output.mkdir(parents=True, exist_ok=True)
    html = [
        "<!doctype html><meta charset=utf-8><title>ArchSearch tile simulation</title>",
        "<h1>Synthetic tile simulation</h1><p>16x16x32 FP16 matmul; synthetic rates, full-miss routes.</p>",
    ]
    for name, tiles, parallel in (("single", 1, False), ("double_buffer", 2, False), ("two_cu", 2, True)):
        result = example(tiles, parallel)
        (output / (name + ".json")).write_text(json.dumps(result, indent=2))
        html.append(f"<h2>{name}: {result['seconds'] * 1e6:.3f} us</h2>")
        for event in result["trace"]:
            if not event["resources"]:
                continue
            left = event["start"] / result["seconds"] * 700
            width = (event["end"] - event["start"]) / result["seconds"] * 700
            html.append(
                f"<div>{escape(event['id'])}<div style='margin-left:{left}px;width:{max(width, 1)}px;background:steelblue;height:12px'></div></div>"
            )
        html.append(
            "<details><summary>Full report</summary><pre>"
            + escape(json.dumps(result, indent=2))
            + "</pre></details>"
        )
        print(name, result["seconds"])
    (output / "index.html").write_text("\n".join(html), encoding="utf-8")


if __name__ == "__main__":
    main()
