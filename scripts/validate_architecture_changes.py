"""Analytic functional checks for architecture changes, not hardware calibration."""
import argparse
import json
import math
from pathlib import Path

from archsearch.architecture.model import Architecture
from archsearch.components.models import Compute, Storage
from archsearch.workload import Program

RATE = 1024e6
TILE_BYTES = 1024


def bandwidth(rate=RATE):
    return dict(read=rate, write=rate, shared=True, total=rate)


def store(identifier, kind="buffer", capacity=16384):
    return dict(id=identifier, type=kind, capacity_bytes=capacity, bandwidth=bandwidth(1e15))


def compute(identifier, rate=RATE):
    return dict(id=identifier, type="compute", operations={"add.fp32": dict(rate=rate, unit="element_op/s")})


def link(identifier, source, target, rate=RATE, latency=0):
    return dict(id=identifier, type="interconnect", src=source, dst=target,
                bandwidth=bandwidth(rate), latency_seconds=latency)


def architecture(components, access=None, pools=None, groups=None):
    return Architecture.from_dict(dict(schema="archsearch.architecture.v1", id="analytic",
        components=components, groups=groups or {}, compute_access=access or {c["id"]: [] for c in components if c["type"] == "compute"}, shared_bandwidth=pools or []))


def compute_case(rate=RATE, separate=False, dependent=False):
    p = Program("independent_compute")
    a, b = p.role("a", Compute), p.role("b", Compute)
    first = p.compute(a, "add.fp32", work=1024, stream="a")
    p.compute(b, "add.fp32", work=1024, stream="b", depends=[first] if dependent else [])
    units = [compute("v0", rate)] + ([compute("v1", rate)] if separate else [])
    return p.compile(architecture(units), dict(roles={"a": "v0", "b": "v1" if separate else "v0"}, routes={})).run()


def transfer_case(rate=RATE, via=False, capacity=2048, cached=False, reuse=False):
    p = Program("transfer")
    external, local = p.role("external", Storage, kind="memory"), p.role("local", Storage, kind="buffer")
    route = p.route("load", external, local, access="read")
    a = p.tensor("A", (256,), "fp32", external, initialized=True)
    b = p.tensor("B", (256,), "fp32", external, initialized=True)
    target = p.tensor("target", (256,), "fp32", local)
    components = [store("dram", "memory"), store("scratch")]
    if via:
        cache = store("cache", "cache", capacity)
        cache.update(hit_policy="writethrough_hit", miss_policy="writethrough_miss",
                     replacement_policy="lru" if cached else "always_miss")
        components += [cache, link("upstream", "dram", "cache", rate),
                       link("downstream", "cache", "scratch", RATE)]
        path = ["upstream", "downstream"]
    else:
        components.append(link("direct", "dram", "scratch", rate, 0.25e-6))
        path = ["direct"]
    for data in ([a, b, a] if reuse else [a]):
        p.copy(data, target, route=route, mode="sync")
    return p.compile(architecture(components), dict(roles={"external": "dram", "local": "scratch"}, routes={"load": path})).run()


def dispatch_case(count, *, transfer=False, shared=False, mode="dynamic"):
    p = Program("dispatch")
    components, units, access, links = [], {}, {}, []
    if transfer:
        external = p.role("external", Storage, kind="memory")
        local = p.role("local", Storage, kind="buffer")
        route = p.route("load", external, local, access="read")
        data = p.tensor("source", (4, 256), "fp32", external, initialized=True)
        target = p.tensor("target", (256,), "fp32", local)
        components.append(store("dram", "memory"))
    else:
        unit = p.role("compute", Compute)
    with p.task("tiles", grid=(4,)) as (i,):
        if transfer:
            p.copy(data[i, :], target, route=route)
        else:
            p.compute(unit, "add.fp32", work=1024)
    for i in range(count):
        name = f"cu{i}"
        if transfer:
            components += [store(name), link(name + "_load", "dram", name)]
            links.append(name + "_load")
            units[name] = dict(roles={"local": name}, routes={"load": [name + "_load"]})
        else:
            components.append(compute(name))
            units[name] = dict(roles={"compute": name}, routes={})
    pools = [dict(id="bus", links=links, bandwidth=bandwidth(),
        model=dict(kind="dynamic", units={key: key.removesuffix("_load") for key in links}))] if shared else []
    mapping = dict(roles={"external": "dram"} if transfer else {}, routes={},
        dispatch=dict(mode=mode, units=units, tasks={"tiles": dict(candidates=list(units))}))
    groups = {f"group_{u}": dict(template="CU", parent=None, max_resident_tasks=1,
                                members=list(v["roles"].values())) for u, v in units.items()}
    return p.compile(architecture(components, access, pools, groups), mapping).run()


def matmul_case(scale=1):
    p = Program("matrix_service")
    local, cube = p.role("local", Storage, kind="buffer"), p.role("cube", Compute)
    a = p.tensor("A", (16, 16), "fp16", local, initialized=True)
    b = p.tensor("B", (16, 16), "fp16", local, initialized=True)
    c = p.tensor("C", (16, 16), "fp32", local)
    p.matmul(cube, a, b, c, operation="matmul.fp16")
    arch = architecture([store("scratch"), dict(id="cube", type="compute",
        operations={"matmul.fp16": dict(rate=8192e6 * scale, unit="FLOP/s")})], {"cube": ["scratch"]})
    return p.compile(arch, dict(roles={"local": "scratch", "cube": "cube"}, routes={})).run()


def overlap_case(dependent=False, scale=1):
    p = Program("overlap")
    external = p.role("external", Storage, kind="memory")
    local, unit = p.role("local", Storage, kind="buffer"), p.role("unit", Compute)
    route = p.route("load", external, local, access="read")
    data = p.tensor("A", (256,), "fp32", external, initialized=True)
    target = p.tensor("target", (256,), "fp32", local)
    p.copy(data, target, route=route, stream="load")
    p.compute(unit, "add.fp32", work=1024, reads=[target] if dependent else [], stream="compute")
    arch = architecture([store("dram", "memory"), store("scratch"), compute("v", RATE * scale),
                         link("load", "dram", "scratch", latency=0.25e-6)], {"v": ["scratch"]})
    result = p.compile(arch, dict(roles={"external": "dram", "local": "scratch", "unit": "v"},
                               routes={"load": ["load"]})).run()
    return result


def run_checks(output=None):
    """Each expected time is an independent closed-form expression in microseconds."""
    records = []
    def check(name, result, expected_us, reason, *, work=None, traffic=None, hits=None, dispatches=None):
        actual = result["seconds"] * 1e6
        if not math.isclose(actual, expected_us, rel_tol=1e-9, abs_tol=1e-9):
            raise AssertionError(f"{name}: expected {expected_us} us, got {actual} us ({reason})")
        if work is not None:
            assert result["work"]["element_op"] == work, (name, result["work"])
        for resource, expected in (traffic or {}).items():
            assert result["resources"][resource]["bytes"] == expected, (name, resource)
        if hits is not None:
            assert result["caches"]["cache"]["hits"] == hits, (name, result["caches"])
        if dispatches is not None:
            assert len(result["dispatches"]) == dispatches
            for unit in {d["unit"] for d in result["dispatches"]}:
                spans = sorted((d["start"], d["end"]) for d in result["dispatches"] if d["unit"] == unit)
                assert all(x[1] <= y[0] + 1e-18 for x, y in zip(spans, spans[1:]))
        assert all(e["end"] >= e["start"] for e in result["trace"])
        records.append(dict(case=name, expected_us=expected_us, actual_us=actual, formula=reason,
                            work=result["work"], checked_bytes=traffic or {}, passed=True))
        if output:
            (output / (name + ".json")).write_text(json.dumps(result, indent=2), encoding="utf-8")
    if output:
        output.mkdir(parents=True, exist_ok=True)
    for scale in (1, 2):
        result = matmul_case(scale)
        assert result["work"]["FLOP"] == 8192
        check(f"matmul_rate_{scale}x", result, 1 / scale, "2*16*16*16 / (8192e6 * scale)")
        check(f"overlap_rate_{scale}x", overlap_case(scale=scale), 1.25,
              "max(1.25 us load, 1/scale us compute)", work=1024)
        check(f"raw_dependency_rate_{scale}x", overlap_case(dependent=True, scale=scale), 1.25 + 1 / scale,
              "1.25 us load + 1/scale us compute; inferred RAW", work=1024)
    check("compute_baseline", compute_case(), 2, "2 * 1024 / 1.024e9", work=2048)
    check("compute_double_rate", compute_case(2 * RATE), 1, "2 * 1024 / 2.048e9", work=2048)
    check("two_independent_units", compute_case(separate=True), 1, "max(1, 1)", work=2048)
    check("two_dependent_units", compute_case(separate=True, dependent=True), 2, "1 + 1; explicit completion dependency", work=2048)
    check("direct_link", transfer_case(), 1.25, "1024 / 1.024e9 + 0.25 us",
          traffic={"link:direct:shared": 1024})
    check("half_link_rate", transfer_case(RATE / 2), 2.25, "1024 / 0.512e9 + 0.25 us",
          traffic={"link:direct:shared": 1024})
    check("two_hop_route", transfer_case(via=True), 2, "1 us + 1 us; full-tile store-and-forward",
          traffic={"link:upstream:shared": 1024, "link:downstream:shared": 1024})
    for capacity, expected, hit, upstream in [(1024, 6, 0, 3072), (2048, 5, 1, 2048)]:
        check(f"reuse_cache_{capacity}", transfer_case(via=True, cached=True, reuse=True, capacity=capacity),
              expected, "A,B,A: 3 cold/evicted loads" if not hit else "A,B,A: 2 misses * 2 us + 1 hit * 1 us",
              hits=hit, traffic={"link:upstream:shared": upstream, "link:downstream:shared": 3072})
    for mode in ("static", "dynamic"):
        for count in (1, 2, 4):
            check(f"{mode}_compute_{count}cu", dispatch_case(count, mode=mode), 4 / count,
                  f"4 independent 1 us tiles / {count} units", work=4096, dispatches=4)
            check(f"{mode}_shared_load_{count}cu", dispatch_case(count, transfer=True, shared=True, mode=mode), 4,
                  "4096 B / fixed shared 1.024e9 B/s", dispatches=4,
                  traffic={"shared_link:bus:shared": 4096})
        check(f"{mode}_independent_load_4cu", dispatch_case(4, transfer=True, mode=mode), 1,
              "4 independent 1024 B links; 1 us each", dispatches=4)
    if output:
        (output / "summary.json").write_text(json.dumps(records, indent=2), encoding="utf-8")
    return records


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--output", type=Path, default=Path("outputs/architecture-functional"))
    args = parser.parse_args()
    results = run_checks(args.output)
    for result in results:
        print(f'{result["case"]}: {result["actual_us"]:.6f} us (expected {result["expected_us"]:.6f})')
    print(f"PASS: {len(results)} cases; reports: {args.output}")
