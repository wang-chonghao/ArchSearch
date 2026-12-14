"""Compile candidate bindings, leaving actual dynamic selection to the event engine.

Each grid element references shared validated operation templates. Concrete task
identities and event nodes are materialized only for the selected candidate. Shared data identities survive
across candidates so cache/bandwidth state belongs to the single running engine.
"""

from copy import copy, deepcopy
from itertools import product
import json
from collections import defaultdict
from math import prod

from archsearch.components.models import Storage
from archsearch.validation import ancestors, fields, names, number, require

from .ir import Block, evaluate
from .regions import RegionFrontier
from .relocation import translation_model, relocate
from .packed import PackedRows
from .lowering import CompiledWorkload, compile_program


def compile_dispatch(program, architecture, binding, parameters, max_tasks):
    fields(binding, ("dispatch",), ("roles", "routes", "parameters", "partitions", "active_units"))
    spec = binding["dispatch"]
    fields(spec, ("mode", "units", "tasks"), ("policy", "dependencies"))
    mode = spec["mode"]
    require(mode in ("static", "dynamic"), "dispatch mode must be static or dynamic")
    require(spec.get("policy", "oldest_ready") == "oldest_ready", "unsupported dispatch policy")
    require(isinstance(spec["units"], dict) and spec["units"], "dispatch needs candidate units")
    params = {**binding.get("parameters", {}), **parameters}
    require(
        all(isinstance(b, Block) and b.kind == "task" for b in program.body),
        "dispatch requires top-level Task blocks; put operations and loops inside tasks",
    )
    task_names = [b.name for b in program.body]
    require(len(set(task_names)) == len(task_names), "dispatch task names must be unique")
    require(set(spec["tasks"]) == set(task_names), "dispatch configuration must cover all Task blocks")
    number(max_tasks, "max_tasks", integer=True)

    units, unit_bindings, shared_roles = {}, {}, set()
    for unit, value in spec["units"].items():
        require(isinstance(unit, str) and unit, "unit name must be nonempty")
        fields(value, (), ("roles", "routes"))
        roles = {**binding.get("roles", {}), **value.get("roles", {})}
        routes = {**binding.get("routes", {}), **value.get("routes", {})}
        require(set(roles) == set(program.roles), f"{unit}: bind all roles")
        units[unit] = {}
        unit_bindings[unit] = dict(
            roles=roles,
            routes=routes,
            partitions=binding.get("partitions", {}),
            active_units=binding.get("active_units", {}),
        )

    # Only globally bound Memory roles may carry data between dispatched tasks.
    for key in program.roles:
        require(all((ref if isinstance(ref, str) else ref.id) in architecture.components
                    for ref in (b["roles"][key] for b in unit_bindings.values())), f"unknown component for {key}")
        components = [
            architecture.components[
                (b["roles"][key] if isinstance(b["roles"][key], str) else b["roles"][key].id)
            ]
            for b in unit_bindings.values()
        ]
        if all(isinstance(c, Storage) and c.kind == "memory" for c in components):
            require(
                len({c.id for c in components}) == 1, f"{key}: global Memory binding must be common to units"
            )
            shared_roles.add(key)

    groups, templates, template_keys = [], {}, {}
    plan_cache, reserved, first_plan = {}, {}, None
    # Charge each physical group once, even when several of its components are used.
    parents = {member: g.id for g in architecture.groups.values() for member in g.members}
    limits = {g.id: g.max_resident_tasks for g in architecture.groups.values() if g.max_resident_tasks}
    global_endpoints = {c.id for c in architecture.components.values()
                        if isinstance(c, Storage) and c.kind == "memory"}
    requirements = {}
    requirement_ids = {}
    global_regions = {}
    global_views = {}
    hazards = RegionFrontier()
    explicit = spec.get("dependencies", {})
    require(isinstance(explicit, dict), "dependencies must be a group-to-dependencies object")
    for dependencies in explicit.values():
        names(dependencies, "group dependencies")
    total = 0
    signature_cache, effects_cache = {}, {}
    compiled_tiles = 0
    for block in program.body:
        config = spec["tasks"][block.name]
        fields(config, ("candidates",), ("placement",))
        candidates = config["candidates"]
        require(
            isinstance(candidates, list) and candidates and len(set(candidates)) == len(candidates),
            "candidates must be a nonempty unique list",
        )
        require(set(candidates) <= set(units), "unknown candidate unit")
        require(mode == "static" or "placement" not in config, "dynamic mode cannot fix placement")
        sizes = [number(evaluate(n, params), "grid extent", integer=True) for n in block.extents]
        require(prod(sizes) <= max_tasks, "dispatch grid exceeds expansion limit")
        placement = config.get("placement", "round_robin")
        translations = translation_model(program, block, params)
        relocated_cache = {}
        for ordinal, indices in enumerate(product(*(range(n) for n in sizes))):
            group_id = block.name + "[" + ",".join(map(str, indices)) + "]"
            eligible = list(candidates)
            if mode == "static":
                if callable(placement):
                    chosen = placement(indices, tuple(candidates))
                elif placement == "round_robin":
                    chosen = candidates[ordinal % len(candidates)]
                elif isinstance(placement, dict):
                    require(group_id in placement, f"missing static placement for {group_id}")
                    chosen = placement[group_id]
                else:
                    raise ValueError("placement must be round_robin, a group-to-unit map or a callable")
                require(chosen in candidates, f"{group_id}: placement outside candidate set")
                eligible = [chosen]
            group = dict(
                id=group_id,
                task=block.name,
                indices=list(indices),
                candidates=eligible,
                templates={},
                global_ids={},
                depends=[],
                ordinal=len(groups),
            )
            shared_access = None
            prepared = None
            for unit in eligible:
                fragment = copy(program)
                fragment.body = block.body
                remaining_budget = max_tasks
                require(remaining_budget > 0, "candidate expansion limit exceeded")
                if translations is not None and unit in relocated_cache:
                    origin, canonical = relocated_cache[unit]
                    compiled = relocate(canonical, translations, origin, indices, program, params)
                else:
                    compiled = compile_program(
                        fragment,
                        architecture,
                        unit_bindings[unit],
                        {**params, **dict(zip(block.axes, indices))},
                        remaining_budget,
                        external_initialized=shared_roles,
                        task_local=True,
                        plan_cache=plan_cache,
                        prepared=prepared,
                    )
                    compiled_tiles += 1
                    if translations is not None:
                        relocated_cache[unit] = (indices, compiled)
                if prepared is None:
                    prepared = compiled
                plan = compiled.plan
                if first_plan is None:
                    first_plan = plan
                for endpoint, size in plan["reserved_bytes"].items():
                    reserved[endpoint] = max(reserved.get(endpoint, 0), size)
                total += len(plan["tasks"])
                prefix = f"g{len(groups)}.{unit}."
                data_ids = {}
                for data_id, info in plan["data_regions"].items():
                    role = info["role"]
                    identity = (info["tensor"], tuple(map(tuple, info["bounds"])))
                    if role in shared_roles:
                        if identity not in global_regions:
                            global_regions[identity] = (
                                "global." + str(len(global_regions)),
                                info["initialized"],
                            )
                        data_ids[data_id] = global_regions[identity][0]
                        global_views[data_ids[data_id]] = info
                    else:
                        # Fresh tile values; allocation is reserved until completion.
                        data_ids[data_id] = prefix + data_id
                identity_key = id(plan["tasks"])
                signature = signature_cache.get(identity_key)
                if signature is None:
                    signature = json.dumps(plan["tasks"], sort_keys=True)
                effects = effects_cache.get(signature)
                if effects is None:
                    shared_data = {
                        key for key, info in plan["data_regions"].items() if info["role"] in shared_roles
                    }
                    input_ids, output_ids, all_reads = [], set(), set()
                    produced = RegionFrontier()
                    stage = defaultdict(int)
                    for row in plan["tasks"]:
                        for d in row["reads"]:
                            if d not in shared_data:
                                continue
                            all_reads.add(d)
                            info = plan["data_regions"][d]
                            for missing in produced.missing(info["tensor"], info["bounds"]):
                                relative = tuple(
                                    (a - start, b - start)
                                    for (a, b), (start, _) in zip(missing, info["bounds"])
                                )
                                input_ids.append((d, relative))
                        output_ids.update(d for d in row["writes"] if d in shared_data)
                        for d in row["writes"]:
                            if d in shared_data:
                                info = plan["data_regions"][d]
                                produced.access(info["tensor"], info["bounds"], row["id"], write=True)
                        if row["kind"] == "transfer":
                            for endpoint in row["potential_path"][1:-1]:
                                if plan.get("cache_models", {}).get(endpoint) != "lru":
                                    stage[endpoint] += row["bytes"]
                    effects = input_ids, output_ids, all_reads, stage
                    effects_cache[signature] = effects
                input_ids, output_ids, all_reads, stage
                read_set = {data_ids[d] for d in all_reads}
                inputs = []
                for d, relative in input_ids:
                    info = plan["data_regions"][d]
                    bounds = tuple(
                        (a + start, b + start) for (a, b), (start, _) in zip(relative, info["bounds"])
                    )
                    inputs.append((info["tensor"], bounds, info["initialized"]))
                write_set = {data_ids[d] for d in output_ids}
                demand = {k: v for k, v in plan["reserved_bytes"].items() if v and k not in global_endpoints}
                for endpoint, size in stage.items():
                    demand[endpoint] = demand.get(endpoint, 0) + size
                resource_key = (signature, tuple(sorted(demand.items())))
                if resource_key not in requirement_ids:
                    members = {architecture.endpoints[k].id for k in demand}
                    members.update(plan_row["component"] for plan_row in plan["tasks"]
                                   if plan_row["kind"] == "compute")
                    slots = set()
                    for member in members:
                        while member in parents:
                            member = parents[member]
                            if member in limits:
                                slots.add(member)
                    rid = str(len(requirements))
                    requirements[rid] = dict(bytes=demand, slots=sorted(slots))
                    requirement_ids[resource_key] = rid
                group.setdefault("requirements", {})[unit] = requirement_ids[resource_key]
                require(
                    shared_access is None or shared_access == (read_set, write_set, inputs),
                    "candidate mappings change global memory effects",
                )
                shared_access = (read_set, write_set, inputs)
                if signature not in template_keys:
                    template_id = "template." + str(len(templates))
                    template_keys[signature] = template_id
                    templates[template_id] = plan["tasks"]
                    signature_cache[identity_key] = signature
                group["templates"][unit] = template_keys[signature]
                if not group["global_ids"]:
                    views = PackedRows()
                    for local, info in plan["data_regions"].items():
                        views.append(dict(local=local, **info))
                    group["region_views"] = views.freeze()
                    global_ids = PackedRows()
                    for local, global_id in data_ids.items():
                        if global_id.startswith("global."):
                            global_ids.append({"local": local, "global": global_id})
                    group["global_ids"] = global_ids.freeze()
            group["_reads"], group["_writes"], group["_inputs"] = shared_access
            group["depends"] = list(explicit.get(group_id, []))
            groups.append(group)

    require(first_plan is not None, "no dispatch tasks")
    require(set(explicit) <= {g["id"] for g in groups}, "dependencies reference unknown group")
    lineage = ancestors({g["id"]: g["depends"] for g in groups})
    # Explicit ordering can put a producer later in the original ready queue.
    # Infer memory hazards in a topological order, while leaving the dispatch queue intact.
    for group in sorted(groups, key=lambda g: len(lineage[g["id"]])):
        key = group["id"]
        reads = group.pop("_reads")
        writes = group.pop("_writes")
        deps = set(group["depends"])
        for tensor, bounds, initialized in group.pop("_inputs"):
            require(
                not hazards.missing(tensor, bounds, initialized),
                f"{key}: uninitialized global read of {tensor} region {bounds}",
            )
        for write, refs in ((False, sorted(reads)), (True, sorted(writes))):
            for datum in refs:
                info = global_views[datum]
                deps.update(
                    hazards.access(
                        info["tensor"],
                        info["bounds"],
                        key,
                        write=write,
                        initialized=info["initialized"],
                        allow_uninitialized=True,
                    )
                )
        group["depends"] = sorted(deps)
    ancestors({g["id"]: g["depends"] for g in groups})
    merged = {
        k: deepcopy(v) for k, v in first_plan.items() if k not in ("tasks", "data_regions", "task_roles")
    }
    merged["tasks"] = []
    merged["task_templates"] = templates
    merged["reserved_bytes"] = reserved
    # Per-resident staging is included in demand. Global tensors are reserved once.
    merged["dispatch_staging"] = {}
    fixed = {k: v for k, v in reserved.items() if k in global_endpoints and v}
    for request in requirements.values():
        for endpoint, size in request["bytes"].items():
            require(size + fixed.get(endpoint, 0) <= merged["selected_capacities"][endpoint],
                    f"{endpoint}: full-miss staging exceeds capacity")
    merged["dispatch"] = dict(
        mode=mode,
        policy="oldest_ready",
        units=units,
        groups=groups,
        residency="capacity", requirements=requirements, limits=limits, fixed_bytes=fixed,
    )
    merged["structured_workload"]["expanded_tasks"] = 0
    merged["structured_workload"]["compiled_tile_bindings"] = compiled_tiles
    merged["structured_workload"]["candidate_operations"] = total
    merged["structured_workload"]["template_operations"] = sum(map(len, templates.values()))
    merged["structured_workload"]["template_count"] = len(templates)
    merged["structured_workload"]["scheduling"] = "runtime task admission, nonpreemptive candidate binding"
    return CompiledWorkload({}, binding, merged)
