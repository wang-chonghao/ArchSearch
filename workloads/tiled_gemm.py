"""Small class-bound GEMM example; synthetic rates, not a hardware calibration."""

from archsearch.components.models import Compute, Storage
from archsearch.workload import Program


def make_workload():
    p = Program("tiled_gemm")
    external = p.role("external", Storage, kind="memory")
    local = p.role("local", Storage, kind="buffer")
    tensor = p.role("tensor", Compute)
    load = p.route("load", external, local, access="read")
    store = p.route("store", local, external, access="write")
    m, n, k = (p.param(x) for x in ("M", "N", "K"))
    tile = 16
    for extent in (m, n, k):
        p.require((extent % tile).equals(0), "GEMM demo requires M/N/K multiples of 16")
    a = p.tensor("A", (m, k), "fp16", external, initialized=True)
    b = p.tensor("B", (k, n), "fp16", external, initialized=True)
    c = p.tensor("C", (m, n), "fp32", external)
    al = p.tensor("a_local", (tile, tile), "fp16", local)
    bl = p.tensor("b_local", (tile, tile), "fp16", local)
    acc = p.tensor("acc", (tile, tile), "fp32", local)
    # Explicit full-tile contract for the whole-tile v1 backend.
    # Divisibility is checked at binding time; tails are never silently dropped.
    with p.task("output_tiles", grid=(m // tile, n // tile)) as (mi, ni):
        with p.loop("reduction", k // tile) as ki:
            ea = p.copy(a[mi * tile : (mi + 1) * tile, ki * tile : (ki + 1) * tile], al, route=load)
            eb = p.copy(b[ki * tile : (ki + 1) * tile, ni * tile : (ni + 1) * tile], bl, route=load)
            p.wait(ea, eb)
            p.matmul(tensor, al, bl, acc, operation="matmul.fp16", accumulate=ki > 0)
        p.copy(
            acc,
            c[mi * tile : (mi + 1) * tile, ni * tile : (ni + 1) * tile],
            route=store,
            mode="sync",
            stream="store",
        )
    return p


def make_architecture():
    from archsearch.architecture.model import Architecture

    bw = dict(read=1e12, write=1e12, shared=True, total=1e12)
    return Architecture.from_dict(
        dict(
            schema="archsearch.architecture.v1",
            id="gemm_demo",
            components=[
                dict(id="dram", type="memory", capacity_bytes=1 << 30, bandwidth=bw),
                dict(id="scratch", type="buffer", capacity_bytes=1 << 16, bandwidth=bw),
                dict(id="matrix", type="compute", operations={"matmul.fp16": dict(rate=2e12, unit="FLOP/s")}),
                dict(
                    id="load_link",
                    type="interconnect",
                    src="dram",
                    dst="scratch",
                    bandwidth=bw,
                    latency_seconds=1e-9,
                ),
                dict(
                    id="store_link",
                    type="interconnect",
                    src="scratch",
                    dst="dram",
                    bandwidth=bw,
                    latency_seconds=1e-9,
                ),
            ],
            compute_access={"matrix": ["scratch"]},
            shared_bandwidth=[],
        )
    )


def make_mapping():
    return dict(
        roles={"external": "dram", "local": "scratch", "tensor": "matrix"},
        routes={"load": ["load_link"], "store": ["store_link"]},
        parameters={"M": 32, "N": 32, "K": 32},
    )


if __name__ == "__main__":
    import json

    result = make_workload().compile(make_architecture(), make_mapping()).run()
    print(json.dumps({key: result[key] for key in ("seconds", "microseconds", "work")}, indent=2))
