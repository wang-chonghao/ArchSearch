"""Bounded adapter to the existing whole-tile engine, with explicit limitations."""

from dataclasses import dataclass
import json
from itertools import product
from math import prod

from archsearch.components.models import BufferCache, Cache, Compute, Interconnect
from .ordered import ordered_workload
from .packed import PackedRows, read_rows
from .regions import RegionFrontier
from archsearch.mapping import build_plan
from archsearch.validation import fields, number, require

from .ir import DTYPE_BYTES, Block, elements, evaluate


@dataclass
class CompiledWorkload:
    workload: dict
    mapping: dict
    plan: dict

    def run(self, *, timeline=None, retain_trace=True):
        from archsearch.simulation.engine import simulate

        require(timeline is None or retain_trace, "timeline requires retained trace")
        result = simulate(self.plan, retain_trace=retain_trace)
        if timeline is not None:
            from archsearch.simulation.timeline import write_timeline

            write_timeline(result, timeline)
        return result


def compile_program(
    program,
    architecture,
    binding,
    parameters,
    max_tasks,
    *,
    external_initialized=(),
    task_local=False,
    plan_cache=None,
    prepared=None,
):
    number(max_tasks, "max_tasks", integer=True)
    fields(binding, ("roles", "routes"), ("partitions", "active_units", "parameters"))
    parameters = {**binding.get("parameters", {}), **parameters}
    for condition, message in program.constraints:
        result = evaluate(condition, parameters)
        require(type(result) is bool and result, message)
    require(binding["roles"].keys() == program.roles.keys(), "bindings must cover exactly declared roles")
    require(binding["routes"].keys() == program.routes.keys(), "bindings must cover exactly declared routes")
    targets, placements_by_role = {}, {}
    for key, role in program.roles.items():
        reference = binding["roles"][key]
        identifier = reference if isinstance(reference, str) else reference.id
        target = architecture.components.get(identifier)
        require(
            isinstance(target, role.component_type),
            f"{key}: expected component class {role.component_type.__name__}",
        )
        if not isinstance(reference, str):
            require(reference == target, f"{key}: component is not from selected architecture")
        if role.kind is not None:
            require(getattr(target, "kind", None) == role.kind, f"{key}: expected storage kind {role.kind}")
        targets[key] = target
        if not isinstance(target, Compute):
            require(
                not isinstance(target, Cache),
                f"{key}: automatic Cache cannot host explicit tensor allocations",
            )
            require(
                not isinstance(target, BufferCache) or role.port == "buffer",
                f'{key}: BufferCache tensor allocations require port="buffer"',
            )
            placements_by_role[key] = identifier + (".buffer" if isinstance(target, BufferCache) else "")

    routes = {}
    for key, (source, target, access) in program.routes.items():
        require(
            source.name in placements_by_role and target.name in placements_by_role,
            f"{key}: route endpoints require storage roles",
        )
        links = binding["routes"][key]
        require(
            isinstance(links, (tuple, list)) and links, f"{key}: route needs Interconnect instances or IDs"
        )
        ids = []
        for ref in links:
            identifier = ref if isinstance(ref, str) else ref.id
            component = architecture.components.get(identifier)
            require(isinstance(component, Interconnect), f"{key}: expected Interconnect")
            require(isinstance(ref, str) or ref == component, f"{key}: foreign Interconnect")
            ids.append(identifier)
        require(
            architecture.components[ids[0]].src == placements_by_role[source.name]
            and architecture.components[ids[-1]].dst == placements_by_role[target.name],
            f"{key}: route endpoints disagree with bound roles",
        )
        routes[key] = dict(links=ids, access=access)

    data, regions, placements, tasks, bindings = [], {}, {}, PackedRows(), {}
    hazards = RegionFrontier()
    region_info = {}
    contexts, task_roles = {}, {}

    def datum(ref, env):
        bounds = ref.concrete(env)
        key = (ref.tensor.name, bounds)
        if key in regions:
            return regions[key], bounds
        identifier = f"d{len(data)}"
        regions[key] = identifier
        data.append(
            dict(
                id=identifier,
                size_bytes=elements(bounds) * DTYPE_BYTES[ref.tensor.dtype],
                initialized=ref.tensor.initialized or ref.tensor.role.name in external_initialized,
            )
        )
        region_info[identifier] = dict(tensor=ref.tensor.name, bounds=bounds)
        placements[identifier] = placements_by_role[ref.tensor.role.name]
        return identifier, bounds

    def emit(op, env, completed, context):
        require(
            len(tasks) < max_tasks,
            f"expanded task limit {max_tasks} exceeded; compact IR retained, "
            "raise max_tasks explicitly for a larger compact operation template",
        )
        attrs, key = op.attrs, f"t{len(tasks)}"
        deps = set()
        for event in attrs["depends"]:
            require(event.index in completed, "completion event is not available in this lexical scope")
            deps.add(completed[event.index])
        reads, writes = [], []
        row = dict(id=key, kind=op.kind, stream=attrs["stream"], depends=[])
        if op.kind == "transfer":
            src, dst = attrs["source"], attrs["target"]
            require(
                src.tensor.dtype == dst.tensor.dtype,
                "copy requires equal dtypes; use explicit conversion compute",
            )
            source_role, target_role, _ = program.routes[attrs["route"]]
            require(
                src.tensor.role is source_role and dst.tensor.role is target_role, "copy route role mismatch"
            )
            a, ab = datum(src, env)
            b, bb = datum(dst, env)
            require(src.shape(env) == dst.shape(env), "copy requires equal region shapes")
            reads, writes = [a], [b]
            row.update(src=a, dst=b, mode=attrs["mode"])
            bindings[key] = dict(route=attrs["route"])
        elif op.kind in ("compute", "matmul"):
            if op.kind == "matmul":
                a, b, out = attrs["a"], attrs["b"], attrs["output"]
                shapes = [r.shape(env) for r in (a, b, out)]
                # Leading singleton axes allow explicit ping-pong buffer slots.
                require(
                    all(len(s) >= 2 and all(x == 1 for x in s[:-2]) for s in shapes),
                    "matmul requires 2D regions",
                )
                (m, k), (kb, n), (cm, cn) = [s[-2:] for s in shapes]
                require(k == kb and (m, n) == (cm, cn), "matmul shape mismatch")
                require(a.tensor.dtype == b.tensor.dtype, "matmul inputs must have equal dtype")
                accumulate = evaluate(attrs["accumulate"], env)
                require(type(accumulate) is bool, "accumulate must resolve to boolean")
                input_regions = (a, b, out) if accumulate else (a, b)
                output_regions = (out,)
                work, unit = 2 * m * n * k, "FLOP"
            else:
                input_regions, output_regions = attrs["reads"], attrs["writes"]
                work, unit = evaluate(attrs["work"], env), attrs["work_unit"]
            reads = list(dict.fromkeys(datum(r, env)[0] for r in input_regions))
            writes = list(dict.fromkeys(datum(r, env)[0] for r in output_regions))
            row.update(
                kind="compute",
                reads=reads,
                writes=writes,
                operation=attrs["operation"],
                work=number(work, "compute work"),
                work_unit=unit,
            )
            task_roles[key] = attrs["unit"].name
            bindings[key] = dict(component=targets[attrs["unit"].name].id)
        else:
            row["for"] = sorted(deps)

        for write, refs in ((False, reads), (True, writes)):
            for ref in refs:
                info = region_info[ref]
                deps.update(
                    hazards.access(
                        info["tensor"],
                        info["bounds"],
                        key,
                        write=write,
                        initialized=data[int(ref[1:])]["initialized"],
                    )
                )
        row["depends"] = sorted(deps)
        contexts[key] = list(context)
        tasks.append(row)
        completed[op.event.index] = key

    iterations = 0

    def walk(body, env, completed, context=()):
        nonlocal iterations
        for node in body:
            if isinstance(node, Block):
                sizes = [
                    number(evaluate(v, env), "grid/loop extent", integer=True, zero=True)
                    for v in node.extents
                ]
                require(prod(sizes) <= max_tasks, "iteration limit exceeded before expansion")
                for indices in product(*(range(n) for n in sizes)):
                    iterations += 1
                    require(iterations <= max_tasks, "iteration limit exceeded before expansion")
                    walk(
                        node.body,
                        dict(env, **dict(zip(node.axes, indices))),
                        dict(completed),
                        (*context, dict(kind=node.kind, name=node.name, indices=list(indices))),
                    )
            else:
                emit(node, env, completed, context)

    if prepared is None:
        walk(program.body, dict(parameters), {})
        workload = dict(schema="archsearch.workload.v1", id=program.id, data=data, tasks=tasks.freeze())
    else:
        # The same tile has identical logical operations on every candidate.
        # Rebind components/routes without re-expanding its loops and hazards.
        region_info = prepared.plan["data_regions"]
        workload = prepared.workload
        tasks = workload["tasks"]
        task_roles = prepared.plan["task_roles"]
        contexts = {t["id"]: t["source_context"] for t in prepared.plan["tasks"]}
        placements = {
            key: placements_by_role[info["role"]] for key, info in prepared.plan["data_regions"].items()
        }
        bindings = {
            key: (dict(component=targets[task_roles[key]].id) if key in task_roles else dict(value))
            for key, value in prepared.mapping["bindings"].items()
        }
    mapping = dict(
        schema="archsearch.mapping.v1",
        id=program.id + ".binding",
        architecture=architecture.id,
        workload=program.id,
        placements=placements,
        partitions=binding.get("partitions", {}),
        routes=routes,
        bindings=bindings,
        active_units=binding.get("active_units", {}),
    )
    touched = {info["tensor"] for info in region_info.values()}
    # Reserve full declared allocations, even when only a subregion is touched.
    allocation = {}
    for tensor in program.tensors.values():
        if task_local and tensor.role.name not in external_initialized and tensor.name not in touched:
            continue
        dims = [number(evaluate(n, parameters), "tensor extent", integer=True) for n in tensor.shape]
        endpoint = placements_by_role[tensor.role.name]
        size = prod(dims) * DTYPE_BYTES[tensor.dtype]
        grain = getattr(targets[tensor.role.name], "allocation_granularity_bytes", None)
        if grain:
            size = ((size + grain - 1) // grain) * grain
        allocation[endpoint] = allocation.get(endpoint, 0) + size

    # Bounds identify data instances, but do not enter cost/route validation.
    # Reuse an immutable validated plan for identical concrete workload shapes.
    cache_key = json.dumps((workload, mapping, allocation), sort_keys=True) if plan_cache is not None else None
    base = plan_cache.get(cache_key) if plan_cache is not None else None
    if base is None:
        base = build_plan(
            architecture,
            ordered_workload(workload, regions=region_info),
            mapping,
            task_sink=PackedRows(),
            allocation_bytes=allocation,
        )
        base["tasks"].freeze()
        if plan_cache is not None:
            plan_cache[cache_key] = base
    contextual = PackedRows()
    for task in read_rows(base["tasks"]):
        task["source_context"] = contexts[task["id"]]
        contextual.append(task)
    plan = {**base, "tasks": contextual.freeze(), "reserved_bytes": dict(base["reserved_bytes"])}
    for endpoint, size in allocation.items():
        require(
            size <= plan["selected_capacities"][endpoint],
            f"{endpoint}: declared tensor allocations exceed capacity",
        )
        plan["reserved_bytes"][endpoint] = max(size, plan["reserved_bytes"][endpoint])
    plan["data_regions"] = {
        identifier: dict(
            tensor=tensor_name,
            bounds=[list(pair) for pair in bounds],
            role=program.tensors[tensor_name].role.name,
            initialized=program.tensors[tensor_name].initialized,
        )
        for (tensor_name, bounds), identifier in regions.items()
    }
    if prepared is not None:
        plan["data_regions"] = prepared.plan["data_regions"]
    for info in plan["data_regions"].values():
        tensor = program.tensors[info["tensor"]]
        if tensor.cache_tile_shape:
            info["cache_tile_shape"] = list(tensor.cache_tile_shape)
            info["tensor_shape"] = [evaluate(n, parameters) for n in tensor.shape]
    plan["task_roles"] = task_roles
    plan["structured_workload"] = dict(
        adapter="whole_tile_v1",
        expanded_tasks=len(tasks),
        dependency_inference="RAW/WAR/WAW on exact rectangular region coverage",
        scheduling="explicit streams; grid shares bound instances and declared buffers",
    )
    return CompiledWorkload(workload, mapping, plan)
