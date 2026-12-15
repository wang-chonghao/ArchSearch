"""Emit resolved C++17 architecture objects without runtime JSON parsing or name lookup."""

import hashlib
import math
from pathlib import Path

from archsearch.components.models import BufferCache, Cache, Compute, Interconnect, Register, Storage
from archsearch.validation import require

CPP_ARTIFACTS = {"native_types.hpp", "architecture.hpp", "architecture.cpp", "inspect.cpp", "CMakeLists.txt"}


def cpp_string(value):
    raw = value.encode("utf-8")
    escaped = "".join(chr(b) if 32 <= b < 127 and b not in (34, 92) else f"\\{b:03o}" for b in raw)
    return f'std::string_view("{escaped}", {len(raw)})'


def integer(value):
    require(type(value) is int and 0 <= value < 2**64, "C++ capacity exceeds uint64 range")
    return str(value) + "ULL"


def real(value):
    require(math.isfinite(value) and value >= 0, "C++ rate/latency must be finite and nonnegative")
    return repr(float(value))


def bandwidth(value):
    if value is None:
        return "{0.0, 0.0, false, 0.0}"
    return (
        "{"
        + ", ".join(
            (real(value.read), real(value.write), "true" if value.shared else "false", real(value.total or 0))
        )
        + "}"
    )


def emit_cpp(a, stage):
    components = list(a.components.values())
    computers = [c for c in components if isinstance(c, Compute)]
    storages = list(a.endpoints)
    hybrids = [c for c in components if isinstance(c, BufferCache)]
    links = [c for c in components if isinstance(c, Interconnect)]
    groups, ports = list(a.groups), list(a.ports)

    def index(items):
        require(len(items) < 2**32 - 1, "Too many C++ indexed objects")
        return {name: i for i, name in enumerate(items)}

    ci = index([c.id for c in components])
    xi = index([c.id for c in computers])
    si, hi = index(storages), index([c.id for c in hybrids])
    li, gi, pi = index([c.id for c in links]), index(groups), index(ports)
    resources = {}
    for c in computers:
        resources["compute:" + c.id] = ("Compute", xi[c.id])
    for endpoint in storages:
        resources["storage:" + endpoint] = ("Storage", si[endpoint])
    for c in hybrids:
        if c.shared_bandwidth is not None:
            resources["shared_storage:" + c.id] = ("SharedStorage", hi[c.id])
    for c in links:
        resources["link:" + c.id] = ("Link", li[c.id])
    for i, pool in enumerate(a.bandwidth_ports.values()):
        resources["shared_link:" + pool.id] = ("SharedLink", i)
    ri = index(list(resources))
    arrays = []

    def row(*items):
        return "{" + ", ".join(str(v) for v in items) + "}"

    def array(kind, name, rows):
        rows = list(rows)
        arrays.append(
            f"constexpr std::array<{kind}, {len(rows)}> {name} = {{{{\n"
            + "".join("    " + value + ",\n" for value in rows)
            + "}};\n"
        )
        return f"view({name})"

    policy_names = {
        None: "None",
        "writeback_hit": "WritebackHit",
        "allocate_miss": "AllocateMiss",
        "writethrough_hit": "WritethroughHit",
        "writethrough_miss": "WritethroughMiss",
    }

    def policy(value):
        require(value in policy_names, "C++ backend does not implement policy " + str(value))
        return "Policy::" + policy_names[value]

    compute_rows = []
    for c in computers:
        caps = array(
            "Capability",
            f"cap_{xi[c.id]}",
            [
                row(
                    cpp_string(cap.operation),
                    real(cap.rate),
                    "Unit::" + ("Flops" if cap.unit == "FLOP/s" else "ElementOps"),
                )
                for cap in c.operations
            ],
        )
        compute_rows.append(row(ci[c.id], caps))
    compute_view = array("Compute", "computes", compute_rows)
    if any(group.max_resident_tasks for group in a.groups.values()):
        raise ValueError("native API v2 cannot export residency limits; use JSON instance")
    if any(pool.model is not None for pool in a.bandwidth_ports.values()):
        raise ValueError("native API v2 cannot export bandwidth models; use JSON instance")
    storage_rows = []
    for endpoint in storages:
        c = a.endpoints[endpoint]
        if getattr(c, "replacement_policy", "always_miss") != "always_miss":
            raise ValueError("C++ API v2 cannot export replacement_policy=lru; use JSON instance")
        if isinstance(c, BufferCache):
            part = "buffer" if endpoint.endswith(".buffer") else "cache"
            bw = getattr(c, part + "_bandwidth")
            kind, capacity, latency, hybrid = part.title(), 0, 0, str(hi[c.id])
            hit, miss = (c.hit_policy, c.miss_policy) if part == "cache" else (None, None)
        else:
            kind, capacity, latency, hybrid = c.kind.title(), c.capacity_bytes, c.latency_seconds, "none"
            bw = c.bandwidth
            hit, miss = (c.hit_policy, c.miss_policy) if isinstance(c, Cache) else (None, None)
        storage_rows.append(
            row(
                cpp_string(endpoint),
                ci[c.id],
                "StorageKind::" + kind,
                integer(capacity),
                bandwidth(bw),
                real(latency or 0),
                policy(hit),
                policy(miss),
                hybrid,
                "true" if bw is not None else "false",
                "true" if latency is not None else "false",
                row(
                    "true" if getattr(c, "word_bytes", None) is not None else "false",
                    integer(getattr(c, "word_bytes", None) or 0),
                ),
                row(
                    "true" if getattr(c, "allocation_granularity_bytes", None) is not None else "false",
                    integer(getattr(c, "allocation_granularity_bytes", None) or 0),
                ),
            )
        )
    storage_view = array("Storage", "storages", storage_rows)
    hybrid_view = array(
        "Hybrid",
        "hybrids",
        [
            row(
                ci[c.id],
                si[c.id + ".buffer"],
                si[c.id + ".cache"],
                integer(c.capacity_bytes),
                row(*(integer(v) for v in c.buffer_range)),
                row(*(integer(v) for v in c.cache_range)),
                "true" if c.shared_bandwidth else "false",
                bandwidth(c.shared_bandwidth),
            )
            for c in hybrids
        ],
    )
    link_view = array(
        "Link",
        "links",
        [
            row(
                ci[c.id],
                si[c.src],
                si[c.dst],
                pi[a.link_ports[c.id][0]],
                pi[a.link_ports[c.id][1]],
                bandwidth(c.bandwidth),
                real(c.latency_seconds),
            )
            for c in links
        ],
    )
    component_rows = []
    for c in components:
        if isinstance(c, Compute):
            kind, number = "Compute", xi[c.id]
        elif isinstance(c, BufferCache):
            kind, number = "BufferCache", hi[c.id]
        elif isinstance(c, Storage):
            kind, number = ("Register" if isinstance(c, Register) else "Storage"), si[c.id]
        else:
            kind, number = "Link", li[c.id]
        component_rows.append(row(cpp_string(c.id), "ComponentKind::" + kind, number))
    component_view = array("Component", "components", component_rows)
    resource_view = array(
        "Resource",
        "resources",
        [
            row(cpp_string(name), "ResourceKind::" + kind, number)
            for name, (kind, number) in resources.items()
        ],
    )
    port_rows = []
    for key in ports:
        port = a.ports[key]
        refs = array("std::uint32_t", f"port_resources_{pi[key]}", [str(ri[r]) for r in port.resources])
        mask = sum({"read": 1, "write": 2}[v] for v in port.accesses)
        port_rows.append(
            row(
                cpp_string(key),
                ci[port.component],
                "PortKind::" + port.kind.title(),
                mask,
                si[port.endpoint] if port.endpoint is not None else "none",
                refs,
            )
        )
    port_view = array("Port", "ports", port_rows)
    alias_view = array(
        "PortAlias",
        "aliases",
        [row(cpp_string(alias), pi[target]) for alias, target in a.port_aliases.items()],
    )
    access_view = array(
        "ComputeAccess",
        "compute_access",
        [
            row(pi[port], si[storage])
            for port, targets in a.compute_port_access.items()
            for storage in targets
        ],
    )
    shared_rows = []
    for i, pool in enumerate(a.bandwidth_ports.values()):
        refs = array("std::uint32_t", f"pool_links_{i}", [str(li[key]) for key in pool.links])
        shared_rows.append(row(cpp_string(pool.id), bandwidth(pool.bandwidth), refs))
    shared_view = array("SharedBandwidth", "shared_bandwidth", shared_rows)
    group_rows = []
    for key in groups:
        g = a.groups[key]
        refs = array(
            "Member",
            f"group_members_{gi[key]}",
            [
                row("MemberKind::Group", gi[m]) if m in gi else row("MemberKind::Component", ci[m])
                for m in g.members
            ],
        )
        group_rows.append(
            row(
                cpp_string(key),
                cpp_string(g.template),
                gi[g.parent] if g.parent is not None else "none",
                refs,
            )
        )
    group_view = array("Group", "groups", group_rows)
    suffix = hashlib.sha256(("".join(arrays) + a.id).encode("utf-8")).hexdigest()[:20]
    namespace, target = "archsearch::generated::arch_" + suffix, "arch_" + suffix
    (stage / "native_types.hpp").write_text(
        Path(__file__).with_name("native_types.hpp").read_text(encoding="utf-8"), encoding="utf-8"
    )
    (stage / "architecture.hpp").write_text(
        '#pragma once\n#include "native_types.hpp"\n\n'
        f"namespace {namespace} {{\nconst native::Architecture& get_architecture() noexcept;\n}}\n",
        encoding="utf-8",
    )
    architecture = row(
        2,
        cpp_string(a.id),
        component_view,
        compute_view,
        storage_view,
        hybrid_view,
        link_view,
        resource_view,
        port_view,
        alias_view,
        access_view,
        shared_view,
        group_view,
    )
    (stage / "architecture.cpp").write_text(
        '#include "architecture.hpp"\n\n'
        f"namespace {namespace} {{\nusing namespace archsearch::native;\nnamespace {{\n"
        + "".join(arrays)
        + "constexpr Architecture instance = "
        + architecture
        + ";\n}\n"
        + "const native::Architecture& get_architecture() noexcept { return instance; }\n}\n",
        encoding="utf-8",
    )
    (stage / "inspect.cpp").write_text(
        '#include "architecture.hpp"\n#include <iostream>\n\nint main() {\n'
        f"    const auto& a = {namespace}::get_architecture();\n"
        '    std::cout << "architecture=" << a.id << "\\ncomponents=" << a.components.size\n'
        '              << "\\ncomputes=" << a.computes.size << "\\nstorages=" << a.storages.size\n'
        '              << "\\nlinks=" << a.links.size << "\\ngroups=" << a.groups.size << "\\n";\n'
        "}\n",
        encoding="utf-8",
    )
    (stage / "CMakeLists.txt").write_text(
        "cmake_minimum_required(VERSION 3.16)\n"
        f"project({target} LANGUAGES CXX)\nadd_library({target} STATIC architecture.cpp)\n"
        f"target_compile_features({target} PUBLIC cxx_std_17)\n"
        f"target_include_directories({target} PUBLIC .)\n"
        f"add_executable({target}_inspect inspect.cpp)\ntarget_link_libraries({target}_inspect PRIVATE {target})\n",
        encoding="utf-8",
    )
    (stage / "README.md").write_text(
        f"# {a.id}: compiled C++ architecture\n\n"
        "The generated C++ contains a constexpr architecture object and resolved numeric references.\n"
        "get_architecture() returns a const reference; no JSON, Python, heap allocation or topology assembly is used.\n"
        "Mutable execution state and timing simulation are not included.\n\n"
        "Build with C++17:\n\n    cmake -S . -B build\n    cmake --build build\n\n"
        f"Library target: {target}\nInspector target: {target}_inspect\n\n"
        '#include "architecture.hpp"\n'
        f"const auto& architecture = {namespace}::get_architecture();\n\n"
        "BufferCache endpoint capacity is selected from hybrid ranges by the workload mapping; "
        "its zero placeholder is not a physical capacity.\n"
        "Native API 2: rebuild callers and libraries together. Check bandwidth_modeled and latency_modeled "
        "before using Register access costs; optional register attributes also carry present flags.\n"
        "The companion JSON is provenance/editing input only, not a C++ runtime dependency.\n",
        encoding="utf-8",
    )
    return CPP_ARTIFACTS
