"""Translate the frozen GTSim PPU 1.5 profile into an inspectable ArchDSL instance."""

import argparse
import hashlib
import json
import math
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]


def read_profile(path):
    values = {}
    for line in Path(path).read_text(encoding="utf-8").splitlines():
        line = line.split("#", 1)[0].strip()
        if not line:
            continue
        key, value = line.split("=", 1)
        key, value = key.strip(), value.strip()
        if key in values:
            raise ValueError("Duplicate profile key: " + key)
        values[key] = value
    return values


def build(profile):
    p = read_profile(profile)
    if p.get("arch") != "ppu15":
        raise ValueError("Expected PPU 1.5 profile")
    if (
        p.get("local_cache_write_miss") != "write_through"
        or p.get("device_cache_write_miss") != "allocate_written_bytes"
        or p.get("shared_port_mode") != "shared"
        or p.get("cus_per_kvd") != "1"
        or p.get("tile_latency_mode") != "incremental"
    ):
        raise ValueError("Unsupported source storage semantics")
    hz = float(p["core_frequency_mhz"]) * 1e6
    cu_count, per_ce = int(p["cu_count"]), int(p["cus_per_local_cache"])
    if not math.isfinite(hz) or hz <= 0 or cu_count <= 0 or per_ce <= 0:
        raise ValueError("Invalid source topology/clock")
    records = []

    def scalar(key, scale=1):
        value = float(p[key]) * scale
        if not math.isfinite(value) or value < 0:
            raise ValueError("Invalid source parameter: " + key)
        return value

    def bw(read, write=None, total=None):
        write = read if write is None else write
        return dict(read=read, write=write, shared=True, total=read if total is None else total)

    def storage(kind, cap, read, write, latency, policy=None, scale=hz):
        capacity = int(p[cap])
        r, w = scalar(read, scale), scalar(write, scale)
        if capacity <= 0 or max(r, w) <= 0:
            raise ValueError("Invalid storage capacity/rate")
        spec = dict(
            type=kind, capacity_bytes=capacity, bandwidth=bw(r, w), latency_seconds=scalar(latency, 1 / hz)
        )
        if policy:
            spec.update(hit_policy=policy[0], miss_policy=policy[1])
        records.append(
            dict(
                template=cap,
                source_keys=[cap, read, write, latency],
                capacity_bytes=capacity,
                read_Bps=r,
                write_Bps=w,
                total_Bps=r,
                latency_seconds=spec["latency_seconds"],
                conversion="B/cycle * core_hz; cycles / core_hz; HBM GB/s * 1e9",
                source_latency=p["tile_latency_source"],
            )
        )
        return spec

    templates = {
        "HBM": storage(
            "memory",
            "dram_size_bytes",
            "dram_bandwidth_gbps",
            "dram_bandwidth_gbps",
            "dram_latency_cycles",
            scale=1e9,
        ),
        "LLC": storage(
            "cache",
            "device_cache_bytes",
            "device_cache_bytes_per_cycle",
            "device_cache_write_bytes_per_cycle",
            "device_cache_latency_cycles",
            ("writeback_hit", "allocate_miss"),
        ),
        "L2": storage(
            "cache",
            "local_cache_bytes",
            "local_cache_bytes_per_cycle",
            "local_cache_write_bytes_per_cycle",
            "local_cache_latency_cycles",
            ("writethrough_hit", "writethrough_miss"),
        ),
        "KVD": storage(
            "cache",
            "kvd_bytes",
            "kvd_bytes_per_cycle",
            "kvd_write_bytes_per_cycle",
            "kvd_latency_cycles",
            ("writethrough_hit", "writethrough_miss"),
        ),
        "TSM": storage(
            "buffer",
            "shared_bytes_per_cu",
            "shared_bytes_per_cycle",
            "shared_bytes_per_cycle",
            "shared_latency_cycles",
        ),
    }
    templates["REGISTER"] = dict(
        type="register",
        capacity_bytes=int(p["register_bytes_per_cu"]),
        word_bytes=int(p["register_estimate_word_bytes"]),
    )
    records.append(
        dict(
            template="REGISTER",
            source_keys=["register_bytes_per_cu", "register_estimate_word_bytes"],
            capacity_bytes=int(p["register_bytes_per_cu"]),
            word_bytes=int(p["register_estimate_word_bytes"]),
            note="Logical capacity accounting word, not port width; bandwidth, latency and allocation grain unmodeled",
        )
    )
    operations = {fu: {} for fu in ("CUBE", "VALU", "SFU", "SHFL")}
    omitted = []
    for key, value in p.items():
        if key.startswith("tile_peak.cube."):
            rate, source = value.split()
            op = "matmul." + key.removeprefix("tile_peak.cube.")
            operations["CUBE"][op] = dict(rate=float(rate) * hz, unit="FLOP/s")
            records.append(
                dict(
                    operation=op,
                    resource="CUBE",
                    source_key=key,
                    source=source,
                    rate=float(rate) * hz,
                    unit="FLOP/s",
                )
            )
        elif key.startswith("cost."):
            op, dtype, output, pack = key.removeprefix("cost.").split(".")
            if dtype == "*" or pack != "0":
                omitted.append(dict(source_key=key, reason="Wildcard dtype/packing dispatch not implemented"))
                continue
            fu, rate, grain, lowered, tail, unit, flops, source = value.split()
            # Keep the frozen GTSim profile unchanged; normalize its unit label.
            fu = "VALU" if fu == "SIMD" else fu
            name = op + "." + dtype + ("." + output if output != "*" else "")
            if fu not in operations or name in operations[fu]:
                raise ValueError("Unsupported or duplicate compute capability: " + key)
            # Vector rates count element operations, including FMA as one operation.
            operations[fu][name] = dict(rate=float(rate) * hz, unit="element_op/s")
            records.append(
                dict(
                    operation=name,
                    resource=fu,
                    source_key=key,
                    source=source,
                    rate=float(rate) * hz,
                    unit="element_op/s",
                    flops_per_element=int(flops),
                    logical_grain=int(grain),
                    lowered_grain=int(lowered),
                    note="Grain/rounding not enforced; tail ignored by source basic model",
                )
            )
    for unit, caps in operations.items():
        templates[unit] = dict(type="compute", operations=caps)
    hbm_bw, llc_bw = templates["HBM"]["bandwidth"], templates["LLC"]["bandwidth"]
    l2_bw = templates["L2"]["bandwidth"]
    templates["link"] = dict(type="interconnect", bandwidth=llc_bw, latency_seconds=0)
    ce_read = scalar("local_cache_fabric_read_bytes_per_cycle", hz)
    ce_write = scalar("fabric_ce_write_bytes_per_cycle", hz) or llc_bw["write"]

    # Read and write transactions have separate directed payload links; budgets share at storage/pools.
    def link(identifier, src, dst, bandwidth, access, latency=0):
        capacity = bandwidth[access]
        return dict(
            id=identifier,
            template="link",
            attributes=dict(
                src=src,
                dst=dst,
                bandwidth=bw(
                    capacity if access == "read" else 0, capacity if access == "write" else 0, capacity
                ),
                latency_seconds=latency,
            ),
        )

    templates["CU"] = dict(
        type="group",
        instances=[dict(id=unit.lower(), template=unit) for unit in operations]
        + [
            dict(id="tsm", template="TSM"),
            dict(id="kvd", template="KVD"),
            dict(id="register", template="REGISTER"),
        ],
        ports={"tsm": "tsm:data", "kvd": "kvd:data", "register": "register:data"},
        # Compute operands reside in registers.
        compute_access={unit.lower(): ["register:data"] for unit in operations},
    )
    # Internal links inherit store ceilings pending measured link parameters.
    for endpoint in ("tsm", "kvd"):
        bandwidth = templates[endpoint.upper()]["bandwidth"]
        templates["CU"]["instances"] += [
            link(f"{endpoint}_to_register", f"{endpoint}:data", "register:data", bandwidth, "read"),
            link(f"register_to_{endpoint}", "register:data", f"{endpoint}:data", bandwidth, "write"),
        ]
    templates["CE"] = dict(type="group", instances=[], ports={"l2": "l2:data"}, compute_access={})
    counts = [min(per_ce, cu_count - start) for start in range(0, cu_count, per_ce)]
    instances = [
        dict(id="hbm", template="HBM"),
        dict(id="llc", template="LLC"),
        link("hbm_to_llc", "hbm:data", "llc:data", hbm_bw, "read"),
        link("llc_to_hbm", "llc:data", "hbm:data", hbm_bw, "write"),
    ]
    fabric_links = []
    for ce, count in enumerate(counts):
        members = [dict(id="l2", template="L2")]
        for cu in range(count):
            members.append(dict(id=f"cu{cu}", template="CU"))
            for endpoint in ("tsm", "kvd"):
                members += [
                    link(f"to_cu{cu}_{endpoint}", "l2:data", f"cu{cu}:{endpoint}", l2_bw, "read"),
                    link(f"from_cu{cu}_{endpoint}", f"cu{cu}:{endpoint}", "l2:data", l2_bw, "write"),
                ]
        instances.append(dict(id=f"ce{ce}", template="CE", attributes={"instances": members}))
        down, up = f"to_ce{ce}", f"from_ce{ce}"
        instances += [
            link(
                down,
                "llc:data",
                f"ce{ce}:l2",
                {"read": ce_read},
                "read",
                scalar("fabric_latency_cycles", 1 / hz),
            ),
            link(
                up,
                f"ce{ce}:l2",
                "llc:data",
                {"write": ce_write},
                "write",
                scalar("fabric_latency_cycles", 1 / hz),
            ),
        ]
        fabric_links += [down, up]
    templates["LLC"]["ports"] = {
        "fabric": dict(bandwidth=llc_bw["total"], policy="per_request", links=fabric_links)
    }
    digest = hashlib.sha256(Path(profile).read_bytes()).hexdigest()
    dsl = dict(
        schema="archsearch.archdsl.v1",
        id="ppu15",
        description="GTSim basic profile architecture trial; source device.cfg SHA256 "
        + digest
        + ". See architectures/ppu15/provenance.json for assumptions and unported behavior.",
        templates=templates,
        instances=instances,
        compute_access={},
    )
    provenance = dict(
        schema="archsearch.ppu15-import.v1",
        source_sha256=digest,
        clock_hz=hz,
        cu_count=cu_count,
        ce_count=len(counts),
        cus_per_ce=counts,
        imported=records,
        ce_return_Bps=ce_read,
        ce_write_ceiling_Bps=ce_write,
        link_bandwidth_note="Unmeasured links inherit endpoint ceilings. Limits are simultaneous, not serial byte charges.",
        omitted_operations=omitted,
        limitations=[
            "Architecture assembly only: no event simulation or performance equivalence claim.",
            "One aggregate CUBE per CU; do not multiply its rate by eight TFUs.",
            "All compute units access Register only; dynamic register allocation remains unimplemented.",
            "CU topology follows the requested KVD/TSM <-> Register <-> Compute model. Internal links inherit store bandwidth ceilings; extra link latency is assumed zero, not measured.",
            "KVD is a cache branch from L2; no invented KVD-to-TSM or direct HBM-to-register shortcut.",
            "Register capacity and logical word size imported; bandwidth, latency and allocation granularity unmodeled.",
            "CE-equal/equal-ready dynamic fabric arbitration is not implemented; only sharing and ceilings are represented.",
            "Cache LRU, fills, dirty eviction/drain, cross-cache invalidation and atomic RMW require runtime implementation.",
            "Write-through decisions describe forwarding and invalidation intent only.",
            "No AIU component or warp scheduler; asynchronous behavior belongs to workload and mapping.",
            "Instruction latency, queue/warp limits and barriers are not imported from the source basic model.",
            "Logical execution grains and all wildcard dtype fallbacks remain unsupported.",
        ],
        register_capacity_bytes_per_cu=int(p["register_bytes_per_cu"]),
        source_fabric_policy={k: p[k] for k in ("fabric_arbitration", "fabric_direction_policy")},
        unmodeled_atomic={k: p[k] for k in p if k.startswith("atomic_")},
    )
    return dsl, provenance


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--profile", type=Path, default=ROOT / "architectures/ppu15/source/device.cfg")
    parser.add_argument("--output", type=Path, default=ROOT / "ArchDSL/ppu15.json")
    parser.add_argument("--provenance", type=Path, default=ROOT / "architectures/ppu15/provenance.json")
    args = parser.parse_args()
    dsl, provenance = build(args.profile)
    # Validate the complete topology before publishing the editable DSL.
    from archsearch.archdsl import compile_architecture

    _, architecture = compile_architecture(dsl)
    for path, value in ((args.output, dsl), (args.provenance, provenance)):
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(json.dumps(value, indent=2, ensure_ascii=False) + "\n", encoding="utf-8")
    print(
        f"PPU 1.5: {provenance['ce_count']} CEs, {provenance['cu_count']} CUs, "
        f"{len(architecture.components)} physical components"
    )


if __name__ == "__main__":
    main()
