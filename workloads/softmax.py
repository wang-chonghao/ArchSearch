"""Row-tiled FP32 softmax timing example; synthetic rates, no numerical execution."""
import argparse
import json
from pathlib import Path
from archsearch.architecture.model import Architecture
from archsearch.components.models import Compute, Storage
from archsearch.workload import Program


def make_workload(rows=4, columns=256):
    if rows < 1 or columns < 2:
        raise ValueError("rows >= 1 and columns >= 2 required")
    p = Program("softmax")
    dram = p.role("dram", Storage, kind="memory")
    local = p.role("local", Storage, kind="buffer")
    valu, sfu, reduce = [p.role(name, Compute) for name in ("valu", "sfu", "reduce")]
    load = p.route("load", dram, local, access="read")
    store = p.route("store", local, dram, access="write")
    x = p.tensor("X", (rows, columns), "fp32", dram, initialized=True)
    y = p.tensor("Y", (rows, columns), "fp32", dram)
    data = p.tensor("data", (columns,), "fp32", local)
    maximum = p.tensor("maximum", (1,), "fp32", local)
    total = p.tensor("total", (1,), "fp32", local)
    with p.task("rows", grid=(rows,)) as (i,):
        p.copy(x[i, :], data, route=load)
        p.compute(reduce, "max.fp32", reads=[data], writes=[maximum], work=columns-1, stream="reduce")
        p.compute(valu, "sub.fp32", reads=[data, maximum], writes=[data], work=columns, stream="valu")
        p.compute(sfu, "exp.fp32", reads=[data], writes=[data], work=columns, stream="sfu")
        p.compute(reduce, "sum.fp32", reads=[data], writes=[total], work=columns-1, stream="reduce")
        p.compute(valu, "div.fp32", reads=[data, total], writes=[data], work=columns, stream="valu")
        p.copy(data, y[i, :], route=store, stream="store")
    return p


def setup(count=1, mode="dynamic", sfu_scale=1, bandwidth_scale=1, max_resident_tasks=1):
    if count < 1 or sfu_scale <= 0 or bandwidth_scale <= 0:
        raise ValueError("positive count and scales required")
    bw = dict(read=1024e6*bandwidth_scale, write=1024e6*bandwidth_scale,
              shared=True, total=1024e6*bandwidth_scale)
    components = [dict(id="dram", type="memory", capacity_bytes=1<<30, bandwidth=bw)]
    access, units, links = {}, {}, []
    for i in range(count):
        prefix = f"cu{i}"
        local = prefix+".local"
        components.append(dict(id=local, type="buffer", capacity_bytes=65536, bandwidth=bw))
        roles = {"local": local}
        for kind, ops, rate in [("valu", ["sub.fp32", "div.fp32"], 256e6),
                                ("sfu", ["exp.fp32"], 256e6*sfu_scale),
                                ("reduce", ["max.fp32", "sum.fp32"], 255e6)]:
            identifier = prefix+"."+kind
            components.append(dict(id=identifier, type="compute",
                operations={op: dict(rate=rate, unit="element_op/s") for op in ops}))
            roles[kind] = identifier
            access[identifier] = [local]
        routes = {}
        for name, src, dst in [("load", "dram", local), ("store", local, "dram")]:
            identifier = prefix+"."+name
            components.append(dict(id=identifier, type="interconnect", src=src, dst=dst,
                                   bandwidth=bw, latency_seconds=0))
            routes[name] = [identifier]
            links.append(identifier)
        units[prefix] = dict(roles=roles, routes=routes)
    arch = Architecture.from_dict(dict(schema="archsearch.architecture.v1", id="softmax_demo",
        components=components, compute_access=access,
        groups={u: dict(template="CU", parent=None, **({} if max_resident_tasks is None else {"max_resident_tasks": max_resident_tasks}),
                        members=list(v["roles"].values())) for u, v in units.items()},
        shared_bandwidth=[dict(id="bus", links=links, bandwidth=bw,
            model=dict(kind="dynamic", units={link: link.split('.')[0] for link in links}))]))
    mapping = dict(roles={"dram": "dram"}, routes={}, dispatch=dict(mode=mode, units=units,
        tasks={"rows": dict(candidates=list(units))}))
    return arch, mapping


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--output", type=Path, default=Path("outputs/softmax"))
    args = parser.parse_args()
    args.output.mkdir(parents=True, exist_ok=True)
    summary = []
    for count in (1, 2, 4):
        for mode in ("static", "dynamic"):
            arch, mapping = setup(count, mode)
            name = f"{mode}_{count}cu"
            result = make_workload().compile(arch, mapping).run(timeline=args.output/(name+".html"))
            (args.output/(name+".json")).write_text(json.dumps(result, indent=2), encoding="utf-8")
            summary.append(dict(case=name, microseconds=result["microseconds"], work=result["work"]))
    (args.output/"summary.json").write_text(json.dumps(summary, indent=2), encoding="utf-8")
    print(json.dumps(summary, indent=2))
