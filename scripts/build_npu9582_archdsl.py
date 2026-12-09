"""Build the NPU950DT_9582 exploration profile from a frozen TileSim extraction.

No TileSim/PyYAML dependency at generation time. Rates are explicit reference
approximations, not a claim of physical port bandwidth or full timing parity.
"""

import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
PROFILE = ROOT / "architectures/NPU950DT_9582/profile.json"


def build(profile):
    spec, paths = profile["spec"], profile["paths"]
    assert spec["spec_name"] == "950DT_9582"
    aic = spec["core_config"]["cube_core_num"]
    aiv = spec["core_config"]["vec_core_num"]
    assert aiv == 2 * aic and spec["core_config"]["cv_bind"]
    hz = spec["clock_freq"] * 1e6
    vhz = spec["aiv_clock_freq"] * 1e6

    def bw(rate):
        return dict(read=rate, write=rate, shared=True, total=rate)

    def rate(path):
        return paths[path]["aggregate_Bps"]["1"]

    # Nonbinding endpoint envelopes: curves already include path service. These
    # are explicit model plumbing, not invented physical storage port specs.
    local_envelope = 2 * sum(rate(p) for p in paths)
    global_envelope = sum(p["aggregate_Bps"][str(p["reference_cores"])] for p in paths.values())
    templates = {}
    for key, kib in spec["local_mem"].items():
        templates[key] = dict(type="buffer", capacity_bytes=kib * 1024, bandwidth=bw(local_envelope))
    templates["GM"] = dict(
        type="memory", capacity_bytes=spec["share_mem"]["GM"] * 1024, bandwidth=bw(global_envelope)
    )
    templates["L2"] = dict(
        type="cache",
        capacity_bytes=spec["share_mem"]["L2"] * 1024,
        bandwidth=bw(global_envelope),
        hit_policy="writethrough_hit",
        miss_policy="writethrough_miss",
        replacement_policy="always_miss",
    )
    cube = {}
    for dtype, p in profile["cube"]["dtypes"].items():
        if dtype == "FP4":
            continue  # only exposed under MAD_MX below
        cube["matmul." + dtype.lower()] = dict(
            rate=2 * 16 * 16 * p["k_elements_per_work"] * hz, unit="FLOP/s"
        )
    for dtype in ("FP4", "FP8"):
        cube["matmul_mx." + dtype.lower()] = dict(
            rate=512 * profile["cube"]["dtypes"][dtype]["k_elements_per_work"] * hz, unit="FLOP/s"
        )
    templates["Cube"] = dict(type="compute", operations=cube)
    op_names = {
        "VADD": "add",
        "VSUB": "sub",
        "VMUL": "mul",
        "VDIV": "div",
        "VEXP": "exp",
        "VSQRT": "sqrt",
        "VMAX": "max",
        "VMIN": "min",
        "VABS": "abs",
    }
    sizes = {"FP16": 2, "FP32": 4}
    vector = {}
    vector_records = []
    for row in profile["vector"]:
        if row["intrinsic"] not in op_names or row["d_type"] not in sizes:
            continue
        cycles = float(row["computing_cycles"])
        if cycles <= 0:
            continue
        op = op_names[row["intrinsic"]] + "." + row["d_type"].lower()
        vector[op] = dict(
            rate=spec["vec_config"]["vec_size_single_repeat"] / sizes[row["d_type"]] / cycles * vhz,
            unit="element_op/s",
        )
        vector_records.append(
            dict(operation=op, intrinsic=row["intrinsic"], computing_cycles=cycles, rate=vector[op]["rate"])
        )
    templates["Vector"] = dict(type="compute", operations=vector)

    def instance(id, template, **attrs):
        return dict(id=id, template=template, **({"attributes": attrs} if attrs else {}))

    def link_template(path):
        name = "path_" + path.replace("->", "_to_")
        templates.setdefault(name, dict(type="interconnect", bandwidth=bw(rate(path)), latency_seconds=0))
        return name

    def link(id, path, src, dst):
        return instance(id, link_template(path), src=src, dst=dst)

    templates["AIC"] = dict(
        type="group",
        instances=[instance(k, k) for k in ["L1", "L0A", "L0B", "L0C"]] + [instance("cube", "Cube")],
        ports={k: k + ":data" for k in ["L1", "L0A", "L0B", "L0C"]},
        compute_access={"cube:inputs": ["L0A:data", "L0B:data", "L0C:data"], "cube:outputs": ["L0C:data"]},
    )
    for src, dst in [("L1", "L0A"), ("L1", "L0B"), ("L0C", "L1")]:
        templates["AIC"]["instances"].append(link(src + "_to_" + dst, src + "->" + dst, src, dst))
    templates["AIV"] = dict(
        type="group",
        instances=[instance("UB", "UB"), instance("valu", "Vector")],
        ports={"UB": "UB:data"},
        compute_access={"valu:inputs": ["UB:data"], "valu:outputs": ["UB:data"]},
    )
    cluster = [instance("aic", "AIC"), instance("aiv0", "AIV"), instance("aiv1", "AIV")]
    for v in range(2):
        cluster.extend(
            [
                link("fixpipe" + str(v), "L0C->UB", "aic:L0C", f"aiv{v}:UB"),
                link("ub_to_l1_" + str(v), "UB->L1", f"aiv{v}:UB", "aic:L1"),
            ]
        )
    templates["CVPair"] = dict(
        type="group",
        instances=cluster,
        ports={},
        compute_access={},
        shared_bandwidth=[
            dict(id="fixpipe_shared", links=["fixpipe0", "fixpipe1"], bandwidth=bw(rate("L0C->UB")))
        ],
    )
    instances = [instance("gm", "GM"), instance("l2", "L2")] + [
        instance(f"cluster{i}", "CVPair") for i in range(aic)
    ]
    pools = {}
    path_instances = {}
    for i in range(aic):
        for path, src, dst, unit in [
            ("GM->L1", "gm", f"cluster{i}.aic:L1", f"cluster{i}.aic"),
            ("L2->L1", "l2", f"cluster{i}.aic:L1", f"cluster{i}.aic"),
            ("L0C->GM", f"cluster{i}.aic:L0C", "gm", f"cluster{i}.aic"),
        ] + [
            (p, s, d, f"cluster{i}.aiv{v}")
            for v in range(2)
            for p, s, d in [
                ("GM->UB", "gm", f"cluster{i}.aiv{v}:UB"),
                ("L2->UB", "l2", f"cluster{i}.aiv{v}:UB"),
                ("UB->GM", f"cluster{i}.aiv{v}:UB", "gm"),
                ("UB->L2", f"cluster{i}.aiv{v}:UB", "l2"),
            ]
        ]:
            id = path.replace("->", "_to_") + "_" + unit.replace(".", "_")
            instances.append(link(id, path, src, dst))
            path_instances.setdefault(path, []).append(id)
            if path not in pools:
                p = paths[path]
                aggregate = p["aggregate_Bps"][str(p["reference_cores"])]
                pools[path] = dict(
                    id="pool_" + path.replace("->", "_to_"),
                    links=[],
                    bandwidth=bw(aggregate),
                    model=dict(kind="dynamic", units={}),
                )
            pools[path]["links"].append(id)
            pools[path]["model"]["units"][id] = unit
    document = dict(
        schema="archsearch.archdsl.v1",
        id="NPU950DT_9582",
        description="TileSim 950DT_9582 exploration profile: 32 AIC + 64 AIV. Link rates: 64 KiB/core reference; borrowed/extrapolated data, not a fully calibrated physical NoC. See docs/npu950dt-9582.md.",
        templates=templates,
        instances=instances,
        compute_access={},
        shared_bandwidth=list(pools.values()),
    )
    provenance = dict(
        source=profile["source"],
        clock_hz=hz,
        aiv_clock_hz=vhz,
        bandwidth_reference=paths,
        cube_formula="steady state 2*16*16*k_elements_per_work*clock_hz; excludes startup, tails, K alignment",
        vector_formula="256 bytes / dtype_bytes / computing_cycles * aiv_clock_hz",
        vector_records=vector_records,
        nonbinding_storage_envelopes=dict(local_Bps=local_envelope, global_Bps=global_envelope),
        omitted_paths={
            "UB->UB": "same-buffer copy; no artificial storage self-loop",
            "L2->GM": "source aliases L0C->GM, represented only once",
        },
        limitations=[
            "GM/L2 curves are alternate source services, not consecutive physical hops. No unsupported GM->L2 link is invented.",
            "Dynamic per-path pool caps approximate the reference full-chip curve; not exact size/core-count interpolation or cross-path HBM arbitration.",
            "L2 capacity is the SKU 128 MiB, not borrowed SDCM effective capacity. always_miss is an explicit conservative default.",
            "UB is the 248 KiB specification; usable kernel capacity may differ.",
            "Vector instruction timing is inherited from 910B1, not A5 calibrated.",
            "No register capacity was supplied: AIV accesses UB at tile abstraction, no invented register file.",
            "Zero added link latency avoids double counting startup embedded in effective bandwidth.",
            "Per-path read/write fields are symmetric placeholders on directed links, not independent reverse links.",
        ],
    )
    return document, provenance


def main():
    profile = json.loads(PROFILE.read_text(encoding="utf-8"))
    document, provenance = build(profile)
    (ROOT / "ArchDSL/NPU950DT_9582.json").write_text(json.dumps(document, indent=2) + "\n", encoding="utf-8")
    (PROFILE.parent / "provenance.json").write_text(json.dumps(provenance, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
