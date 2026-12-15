"""Declarative binding. Cache-dependent routes remain potential paths, not charged traffic."""

from archsearch.components.models import BufferCache, Cache, Compute, Interconnect, Register, Storage
from archsearch.validation import fields, name, names, number, require


def storage_constraints(visits, storage_bandwidth, hybrids):
    """Preserve local port roles; intermediate cache actions need policy decisions.

    Each visit is (endpoint, accesses, policy_dependent). All visits remain
    potential: a cache hit may remove an upstream source from the actual path.
    """
    constraints = []
    for endpoint, accesses, policy_dependent in visits:
        profile = storage_bandwidth[endpoint]
        if profile is not None and not policy_dependent:
            for access in accesses:
                profile.require_access(access, endpoint)
        constraints.append(
            dict(
                resource="storage:" + endpoint,
                bandwidth=None if profile is None else profile.to_dict(),
                accesses=list(accesses),
                policy_dependent=policy_dependent,
            )
        )
    for component in hybrids.values():
        members = [
            dict(endpoint=endpoint, accesses=list(accesses), policy_dependent=policy_dependent)
            for endpoint, accesses, policy_dependent in visits
            if endpoint in (component.id + ".buffer", component.id + ".cache")
        ]
        if component.shared_bandwidth is not None and members:
            for member in members:
                if not member["policy_dependent"]:
                    for access in member["accesses"]:
                        component.shared_bandwidth.require_access(access, component.id)
            constraints.append(
                dict(
                    resource="shared_storage:" + component.id,
                    bandwidth=component.shared_bandwidth.to_dict(),
                    members=members,
                )
            )
    return constraints


def build_plan(architecture, workload, raw, *, task_sink=None, allocation_bytes=None):
    fields(
        raw,
        ("schema", "id", "architecture", "workload", "placements", "partitions", "routes", "bindings"),
        ("active_units",),
    )
    require(raw["schema"] == "archsearch.mapping.v1", "unsupported mapping schema")
    require(
        raw["architecture"] == architecture.id and raw["workload"] == workload.id,
        "mapping architecture/workload identity mismatch",
    )
    active_units = raw.get("active_units", {})
    require(isinstance(active_units, dict), "active_units must be an object")
    require(
        set(active_units) <= {p.id for p in architecture.bandwidth_ports.values() if p.model is not None},
        "active_units references an unknown modeled bandwidth pool",
    )
    components, endpoints = architecture.components, architecture.endpoints
    hybrids = {c.id: c for c in components.values() if isinstance(c, BufferCache)}
    partitions = raw["partitions"]
    require(
        isinstance(partitions, dict) and partitions.keys() == hybrids.keys(),
        "partitions must select exactly all buffer_cache instances",
    )
    capacities, storage_bandwidth = {}, {}
    for endpoint, component in endpoints.items():
        if isinstance(component, Storage):
            capacities[endpoint], storage_bandwidth[endpoint] = component.capacity_bytes, component.bandwidth
    for key, component in hybrids.items():
        selected = fields(partitions[key], ("buffer", "cache"), context=key)
        for part in ("buffer", "cache"):
            value = number(selected[part], f"{key}.{part} capacity", integer=True, zero=True)
            low, high = getattr(component, part + "_range")
            require(low <= value <= high, f"{key}: {part} partition outside allowed range")
            capacities[key + "." + part] = value
            storage_bandwidth[key + "." + part] = getattr(component, part + "_bandwidth")
        require(
            sum(selected.values()) <= component.capacity_bytes, f"{key}: partitions exceed shared capacity"
        )
    placements = raw["placements"]
    require(
        isinstance(placements, dict) and placements.keys() == workload.data.keys(),
        "placements must cover exactly all data objects",
    )
    reserved = dict.fromkeys(endpoints, 0)
    for datum, endpoint in placements.items():
        name(endpoint)
        require(endpoint in endpoints, f"{datum}: unknown placement endpoint {endpoint}")
        component = endpoints[endpoint]
        require(
            not isinstance(component, Cache)
            and not (isinstance(component, BufferCache) and endpoint.endswith(".cache")),
            "v1 placements cannot pin data in automatically managed caches",
        )
        size = workload.data[datum].size_bytes
        if isinstance(component, Register) and component.allocation_granularity_bytes is not None:
            grain = component.allocation_granularity_bytes
            size = ((size + grain - 1) // grain) * grain
        reserved[endpoint] += size
    if allocation_bytes is not None:
        # DSL views share declared tensor allocations; do not sum overlapping views.
        require(set(allocation_bytes) <= set(endpoints), "unknown allocation endpoint")
        reserved = {endpoint: allocation_bytes.get(endpoint, 0) for endpoint in endpoints}
    for endpoint, size in reserved.items():
        require(
            size <= capacities[endpoint],
            f"{endpoint}: declared tensor allocations exceed capacity"
            if allocation_bytes is not None
            else f"{endpoint}: static reservations exceed capacity",
        )
    routes = {}
    require(isinstance(raw["routes"], dict), "routes: expected object")
    for key, spec in raw["routes"].items():
        name(key)
        fields(spec, ("links", "access"))
        access = spec["access"]
        require(access in ("read", "write"), f"{key}: route access must be read or write")
        refs = names(spec["links"], "route links")
        require(bool(refs), f"{key}: empty route")
        links = []
        for ref in refs:
            require(isinstance(components.get(ref), Interconnect), f"{key}: unknown link {ref}")
            links.append(components[ref])
            components[ref].bandwidth.require_access(access, ref)
        require(all(a.dst == b.src for a, b in zip(links, links[1:])), f"{key}: disconnected directed route")
        path = (links[0].src, *(link.dst for link in links))
        require(len(set(path)) == len(path), f"{key}: cyclic route")
        for endpoint in path[1:-1]:
            component = endpoints[endpoint]
            require(
                isinstance(component, Cache)
                or isinstance(component, BufferCache)
                and endpoint.endswith(".cache"),
                f"{key}: explicit intermediate buffers require separate transfer tasks",
            )
        for pool in architecture.bandwidth_ports.values():
            if set(pool.links) & set(refs):
                pool.bandwidth.require_access(access, pool.id)
        routes[key] = (refs, path, access)
    # Read-for-ownership uses physical read links, never a reversed write link.
    fetch_paths = {}
    if any(getattr(c, "write_allocate_policy", None) == "fetch_on_write" for c in endpoints.values()):
        for link in components.values():
            if not isinstance(link, Interconnect) or not link.bandwidth.read:
                continue
            constraints = [dict(resource="link:" + link.id, bandwidth=link.bandwidth.to_dict(), access="read")]
            for pool in architecture.bandwidth_ports.values():
                if link.id in pool.links:
                    constraints.append(dict(resource="shared_link:" + pool.id, links=[link.id],
                                            bandwidth=pool.bandwidth.to_dict(), access="read"))
            fetch_paths.setdefault(link.src, {}).setdefault(link.dst, []).append(
                dict(link=link.id, latency=link.latency_seconds, constraints=constraints))
    bindings = raw["bindings"]
    required = {key for key, t in workload.tasks.items() if t.kind != "wait"}
    require(
        isinstance(bindings, dict) and bindings.keys() == required,
        "bindings must cover exactly executable tasks",
    )
    tasks = [] if task_sink is None else task_sink
    for task in workload.tasks.values():
        entry = dict(
            id=task.id,
            kind=task.kind,
            stream=task.stream,
            reads=list(task.reads),
            writes=list(task.writes),
            completion_dependencies=list(task.depends),
            submit_after=task.submit_after,
        )
        if task.kind == "compute":
            binding = fields(bindings[task.id], ("component",))
            target = components.get(name(binding["component"]))
            require(isinstance(target, Compute), f"{task.id}: expected compute instance")
            capability = target.capability(task.operation)
            require(capability.unit == task.work_unit + "/s", f"{task.id}: work/throughput unit mismatch")
            require(
                all(
                    placements[d] in architecture.compute_port_access[target.id + ":inputs"]
                    for d in task.reads
                )
                and all(
                    placements[d] in architecture.compute_port_access[target.id + ":outputs"]
                    for d in task.writes
                ),
                f"{task.id}: operand placement inaccessible to compute instance",
            )
            service = number(task.work / capability.rate, "exclusive compute service")
            operand_accesses = {}
            for access, data in (("read", task.reads), ("write", task.writes)):
                for datum in data:
                    operand_accesses.setdefault(placements[datum], set()).add(access)
            entry.update(
                component=target.id,
                operation=task.operation,
                work=task.work,
                work_unit=task.work_unit,
                execution_resource="compute:" + target.id,
                exclusive_service_seconds=service,
                potential_constraints=storage_constraints(
                    [(endpoint, sorted(accesses), False) for endpoint, accesses in operand_accesses.items()],
                    storage_bandwidth,
                    hybrids,
                ),
            )
        elif task.kind == "transfer":
            binding = fields(bindings[task.id], ("route",))
            key = name(binding["route"])
            require(key in routes, f"{task.id}: unknown route {key}")
            refs, path, access = routes[key]
            require(
                path[0] == placements[task.reads[0]] and path[-1] == placements[task.writes[0]],
                f"{task.id}: route endpoints disagree with data placements",
            )
            visits = [(path[0], ("read",), False)]
            visits += [(endpoint, ("read", "write"), True) for endpoint in path[1:-1]]
            visits.append((path[-1], ("write",), False))
            constraints = storage_constraints(visits, storage_bandwidth, hybrids)
            constraints += [
                {
                    "resource": "link:" + link,
                    "bandwidth": components[link].bandwidth.to_dict(),
                    "access": access,
                }
                for link in refs
            ]
            for pool in architecture.bandwidth_ports.values():
                used = set(pool.links) & set(refs)
                if used:
                    constraints.append(
                        dict(
                            resource="shared_link:" + pool.id,
                            bandwidth=pool.bandwidth.to_dict(),
                            links=sorted(used),
                            access=access,
                        )
                    )
            entry.update(
                mode=task.mode,
                route=key,
                access=access,
                potential_path=list(path),
                links=list(refs),
                link_latency_seconds={ref: components[ref].latency_seconds for ref in refs},
                bytes=workload.data[task.reads[0]].size_bytes,
                potential_constraints=constraints,
                cache_policies={
                    endpoint: dict(hit=endpoints[endpoint].hit_policy, miss=endpoints[endpoint].miss_policy,
                                   write_policy=endpoints[endpoint].write_policy,
                                   write_allocate_policy=endpoints[endpoint].write_allocate_policy)
                    for endpoint in path
                    if isinstance(endpoints[endpoint], Cache)
                    or isinstance(endpoints[endpoint], BufferCache)
                    and endpoint.endswith(".cache")
                },
            )
        latency_endpoints = {
            c["resource"].removeprefix("storage:")
            for c in entry.get("potential_constraints", [])
            if c["resource"].startswith("storage:")
        }
        storage_latencies = {
            endpoint: endpoints[endpoint].latency_seconds
            for endpoint in sorted(latency_endpoints)
            if isinstance(endpoints[endpoint], Register)
            or isinstance(endpoints[endpoint], Storage)
            and endpoints[endpoint].latency_seconds > 0
        }
        if storage_latencies:
            entry["potential_storage_latency_seconds"] = storage_latencies
        tasks.append(entry)
    return dict(
        schema="archsearch.plan.v1",
        id=name(raw["id"]),
        architecture=architecture.id,
        workload=workload.id,
        status="validated_not_simulated",
        tasks=tasks,
        bandwidth_models={
            pool.id: dict(
                model=pool.model,
                bandwidth=pool.bandwidth.to_dict(),
                active_units=raw.get("active_units", {}).get(pool.id),
            )
            for pool in architecture.bandwidth_ports.values()
            if pool.model is not None
        },
        cache_fetch_paths=fetch_paths,
        cache_writes={
            endpoint: dict(write_policy=c.write_policy, write_allocate_policy=c.write_allocate_policy)
            for endpoint, c in endpoints.items()
            if isinstance(c, Cache) or isinstance(c, BufferCache) and endpoint.endswith(".cache")
        },
        cache_models={
            endpoint: component.replacement_policy
            for endpoint, component in endpoints.items()
            if isinstance(component, Cache)
            or isinstance(component, BufferCache)
            and endpoint.endswith(".cache")
        },
        reserved_bytes=reserved,
        selected_capacities=capacities,
        unmodeled_register_properties={
            key: [
                field
                for field in ("word_bytes", "allocation_granularity_bytes", "bandwidth", "latency_seconds")
                if getattr(component, field) is None
            ]
            for key, component in endpoints.items()
            if isinstance(component, Register)
        },
        assumptions=[
            (
                "Rectangular views share declared tensor allocations; no liveness reuse."
                if allocation_bytes is not None
                else "Whole-tile objects; static non-aliasing reservations; no liveness reuse."
            ),
            "Route constraints are potential visits, not unconditional cache/HBM traffic.",

        ],
    )
