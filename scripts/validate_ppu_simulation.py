"""Reproducible PPU structural simulation and parameter sensitivity checks."""

import json
import tempfile
from copy import deepcopy
from html import escape
from pathlib import Path

from archsearch.architecture.instance import ArchitectureInstance
from archsearch.archdsl import compile_architecture
from archsearch.generator import generate
from archsearch.simulation.runtime import Simulator

ROOT = Path(__file__).resolve().parents[1]


def workloads():
    sizes = {
        "A": 128 * 96 * 2,
        "B": 96 * 64 * 2,
        "localA": 128 * 96 * 2,
        "localB": 96 * 64 * 2,
        "C": 128 * 64 * 4,
    }
    w = {
        "schema": "archsearch.workload.v1",
        "id": "ppu_matmul",
        "data": [{"id": k, "size_bytes": v, "initialized": k in ("A", "B")} for k, v in sizes.items()],
        "tasks": [],
    }
    for operand in ("A", "B"):
        w["tasks"].append(
            {
                "id": "load" + operand,
                "kind": "transfer",
                "stream": "main",
                "depends": [],
                "src": operand,
                "dst": "local" + operand,
                "mode": "async",
            }
        )
    w["tasks"].append(
        {
            "id": "mma",
            "kind": "compute",
            "stream": "main",
            "depends": ["loadA", "loadB"],
            "reads": ["localA", "localB"],
            "writes": ["C"],
            "operation": "matmul.float16.float32",
            "work": 2 * 128 * 64 * 96,
            "work_unit": "FLOP",
        }
    )
    m = {
        "schema": "archsearch.mapping.v1",
        "id": "ppu_matmul",
        "architecture": "ppu15",
        "workload": w["id"],
        "partitions": {},
        "placements": {k: "hbm" if k in ("A", "B") else "ce0.cu0.register" for k in sizes},
        "routes": {
            "load": {
                "access": "read",
                "links": ["hbm_to_llc", "to_ce0", "ce0.to_cu0_tsm", "ce0.cu0.tsm_to_register"],
            }
        },
        "bindings": {
            "loadA": {"route": "load"},
            "loadB": {"route": "load"},
            "mma": {"component": "ce0.cu0.cube"},
        },
    }
    # TSM is an explicit staging buffer, so its register copy is a task.
    m["routes"]["load"]["links"].pop()
    m["routes"]["register_load"] = {"access": "read", "links": ["ce0.cu0.tsm_to_register"]}
    for operand in ("A", "B"):
        staged = "staged" + operand
        w["data"].append({"id": staged, "size_bytes": sizes[operand], "initialized": False})
        m["placements"][staged] = "ce0.cu0.tsm"
        next(t for t in w["tasks"] if t["id"] == "load" + operand)["dst"] = staged
        w["tasks"].insert(
            -1,
            {
                "id": "register" + operand,
                "kind": "transfer",
                "stream": "main",
                "depends": ["load" + operand],
                "src": staged,
                "dst": "local" + operand,
                "mode": "async",
            },
        )
        m["bindings"]["register" + operand] = {"route": "register_load"}
    w["tasks"][-1]["depends"] = ["registerA", "registerB"]
    vector = {
        "schema": "archsearch.workload.v1",
        "id": "ppu_vector_resident",
        "data": [{"id": k, "size_bytes": 4096 * 4, "initialized": k == "x"} for k in ("x", "y", "z")],
        "tasks": [
            {
                "id": "fma" + str(i),
                "kind": "compute",
                "stream": "main",
                "depends": [] if i == 0 else ["fma0"],
                "reads": [src],
                "writes": [dst],
                "operation": "fma.float32",
                "work": 4096,
                "work_unit": "element_op",
            }
            for i, (src, dst) in enumerate((("x", "y"), ("y", "z")))
        ],
    }
    vm = {
        "schema": "archsearch.mapping.v1",
        "id": "ppu_vector",
        "architecture": "ppu15",
        "workload": vector["id"],
        "partitions": {},
        "placements": {k: "ce0.cu0.register" for k in ("x", "y", "z")},
        "routes": {},
        "bindings": {"fma0": {"component": "ce0.cu0.valu"}, "fma1": {"component": "ce0.cu0.valu"}},
    }
    return (w, m), (vector, vm)


def run_cases(output):
    output.mkdir(parents=True, exist_ok=True)
    baseline, _ = compile_architecture(json.loads((ROOT / "ArchDSL/ppu15.json").read_text()))
    cases = {}
    for name in ("baseline", "tensor_2x", "load_links_half", "lru_dynamic"):
        arch = deepcopy(baseline)
        if name == "tensor_2x":
            next(c for c in arch["components"] if c["id"] == "ce0.cu0.cube")["operations"][
                "matmul.float16.float32"
            ]["rate"] *= 2
        elif name == "load_links_half":
            for c in arch["components"]:
                if c["id"] in ("hbm_to_llc", "to_ce0", "ce0.to_cu0_tsm"):
                    for key in ("read", "write", "total"):
                        if key in c["bandwidth"]:
                            c["bandwidth"][key] *= 0.5
        elif name == "lru_dynamic":
            for c in arch["components"]:
                if c["type"] == "cache":
                    c["replacement_policy"] = "lru"
            links = {c["id"]: c for c in arch["components"] if c["type"] == "interconnect"}
            for pool in arch["shared_bandwidth"]:
                units = {}
                for link in pool["links"]:
                    endpoints = (links[link]["src"], links[link]["dst"])
                    owners = [endpoint.split(".")[0] for endpoint in endpoints if endpoint.startswith("ce")]
                    if len(set(owners)) != 1:
                        raise ValueError("PPU pool requires an unambiguous CE owner")
                    units[link] = owners[0]
                pool["model"] = {"kind": "dynamic", "units": units}
        source = output / (name + "-architecture.json")
        source.write_text(json.dumps(arch, indent=2))
        with tempfile.TemporaryDirectory() as temporary:
            instance_path = Path(temporary) / "instance"
            generate(source, instance_path)
            sim = Simulator(ArchitectureInstance.load(instance_path))
            for w, m in workloads():
                key = name + "-" + w["id"]
                result = sim.run(w, m)
                result["validation_scope"] = (
                    "Structural model only; storage port latency/bandwidth omitted; vector inputs pre-resident."
                )
                cases[key] = result
                (output / (key + ".json")).write_text(json.dumps(result, indent=2))
                (output / (w["id"] + "-workload.json")).write_text(json.dumps(w, indent=2))
                (output / (w["id"] + "-mapping.json")).write_text(json.dumps(m, indent=2))
    return cases


def main():
    output = ROOT / "outputs/ppu-simulation-validation"
    cases = run_cases(output)
    html = [
        "<!doctype html><meta charset=utf-8><title>PPU simulation validation</title><h1>PPU structural validation</h1>",
        "<p>Not hardware-calibrated. Vector inputs pre-resident. Storage latency and port bandwidth are not charged.</p>",
    ]
    for key, result in cases.items():
        print(key, result["microseconds"])
        html.append(f"<h2>{escape(key)}: {result['microseconds']:.6f} us</h2>")
        for event in result["trace"]:
            width = (event["end"] - event["start"]) / result["seconds"] * 700
            if width <= 0:
                continue
            left = event["start"] / result["seconds"] * 700
            html.append(
                f"<div>{escape(event['id'])}<div style='margin-left:{left}px;width:{width}px;height:12px;background:steelblue'></div></div>"
            )
        html.append(
            "<details><summary>Report</summary><pre>"
            + escape(json.dumps(result, indent=2))
            + "</pre></details>"
        )
    (output / "index.html").write_text("\n".join(html), encoding="utf-8")


if __name__ == "__main__":
    main()
