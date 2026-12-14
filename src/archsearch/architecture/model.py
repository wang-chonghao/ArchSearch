"""Validated assembly, explicit ports, hierarchy and shared physical resources."""

from dataclasses import dataclass, field, replace
from types import MappingProxyType
from typing import Mapping

from archsearch.components.bandwidth import Bandwidth
from archsearch.components.models import BufferCache, Compute, Interconnect, Storage, parse_component
from archsearch.components.ports import Port
from archsearch.models.cache.strategies import default_policies
from archsearch.validation import ancestors, fields, name, names, number, require, sequence, unique


@dataclass(frozen=True)
class SharedBandwidth:
    id: str
    links: tuple[str, ...]
    bandwidth: Bandwidth
    model: dict | None = field(default=None)


@dataclass(frozen=True)
class ComponentGroup:
    id: str
    template: str
    parent: str | None
    members: tuple[str, ...]
    max_resident_tasks: int | None = None


@dataclass(frozen=True)
class Architecture:
    id: str
    components: Mapping[str, Compute | Storage | BufferCache | Interconnect]
    endpoints: Mapping[str, Storage | BufferCache]
    compute_access: Mapping[str, tuple[str, ...]]
    shared_bandwidth: tuple[SharedBandwidth, ...]
    ports: Mapping[str, Port]
    port_aliases: Mapping[str, str]
    link_ports: Mapping[str, tuple[str, str]]
    compute_port_access: Mapping[str, tuple[str, ...]]
    groups: Mapping[str, ComponentGroup]
    bandwidth_ports: Mapping = field(default_factory=dict)

    @classmethod
    def from_dict(cls, raw, policies=None):
        fields(
            raw,
            ("schema", "id", "components", "compute_access"),
            ("shared_bandwidth", "description", "groups", "port_aliases"),
        )
        require(raw["schema"] == "archsearch.architecture.v1", "unsupported architecture schema")
        from .bandwidth_ports import extract_ports, port_pools
        raw, bandwidth_ports = extract_ports(raw)
        policies = policies or default_policies()
        components = unique(
            (parse_component(c, policies) for c in sequence(raw["components"], "components")), "components"
        )
        require(bool(components), "empty architecture")
        endpoints = {}
        for component in components.values():
            if isinstance(component, Storage):
                endpoints[component.id] = component
            elif isinstance(component, BufferCache):
                for part in ("buffer", "cache"):
                    endpoint = component.id + "." + part
                    require(endpoint not in components, f"virtual endpoint collision: {endpoint}")
                    endpoints[endpoint] = component
        ports = {p.id: p for c in components.values() for p in c.ports}
        endpoint_ports = {p.endpoint: p.id for p in ports.values() if p.kind == "storage"}
        groups = {}
        for key, item in fields_mapping(raw.get("groups", {}), "groups").items():
            name(key)
            require(":" not in key and key not in components, f"group id collision: {key}")
            fields(item, ("template", "parent", "members"), ("max_resident_tasks",), context=key)
            groups[key] = ComponentGroup(
                key, name(item["template"]), item["parent"], names(item["members"], key),
                number(item["max_resident_tasks"], "max_resident_tasks", integer=True)
                if "max_resident_tasks" in item else None,
            )
        ancestry = ancestors(
            {key: () if g.parent is None else (name(g.parent),) for key, g in groups.items()}
        )
        owners = {}
        for key, group in groups.items():
            for member in group.members:
                require(member in components or member in groups, f"{key}: unknown group member {member}")
                require(member not in owners, f"{member}: multiple group owners")
                owners[member] = key
        for key, group in groups.items():
            require(owners.get(key) == group.parent, f"{key}: inconsistent group parent")
        aliases = fields_mapping(raw.get("port_aliases", {}), "port_aliases")
        for alias, target in aliases.items():
            require(
                ":" in name(alias) and alias.rsplit(":", 1)[0] in groups,
                f"{alias}: exposed port requires a group owner",
            )
            require(alias not in ports and bool(alias.rsplit(":", 1)[1]), f"invalid port alias: {alias}")
            name(target, "port target")
        resolved = {}
        active = set()

        def resolve(reference):
            if reference in ports:
                return ports[reference]
            if reference in resolved:
                return ports[resolved[reference]]
            if reference in aliases:
                require(reference not in active, f"port alias cycle: {reference}")
                active.add(reference)
                target = resolve(aliases[reference])
                active.remove(reference)
                owner = owners.get(target.component)
                exposed_by = reference.rsplit(":", 1)[0]
                require(
                    owner is not None and (owner == exposed_by or exposed_by in ancestry[owner]),
                    f"{reference}: group port must expose an internal component",
                )
                resolved[reference] = target.id
                return target
            # Existing files identify storage endpoints without a port suffix.
            require(reference in endpoint_ports, f"unknown storage endpoint or port: {reference}")
            return ports[endpoint_ports[reference]]

        for alias in aliases:
            resolve(alias)
        links = {c.id: c for c in components.values() if isinstance(c, Interconnect)}
        link_ports = {}
        for link in links.values():
            src, dst = resolve(link.src), resolve(link.dst)
            require(src.kind == dst.kind == "storage", f"{link.id}: transfer links require storage ports")
            require(
                "read" in src.accesses and "write" in dst.accesses, f"{link.id}: incompatible port direction"
            )
            require(src.endpoint != dst.endpoint, f"{link.id}: self connection")
            link_ports[link.id] = (src.id, dst.id)
            # Existing plan code consumes canonical storage endpoint IDs.
            components[link.id] = replace(link, src=src.endpoint, dst=dst.endpoint)
        access = fields_mapping(raw["compute_access"], "compute_access")
        compute_ids = {c.id for c in components.values() if isinstance(c, Compute)}
        port_access = {}
        covered = set()
        for unit, references in access.items():
            name(unit)
            if unit in compute_ids:
                selected = components[unit].ports
            else:
                selected = (resolve(unit),)
                require(selected[0].kind == "compute", f"{unit}: expected compute port")
            refs = names(references, "compute_access")
            targets = tuple(resolve(ref) for ref in refs)
            require(all(p.kind == "storage" for p in targets), f"{unit}: expected storage port")
            canonical = tuple(p.endpoint for p in targets)
            require(len(set(canonical)) == len(canonical), f"{unit}: duplicate storage through aliases")
            require(
                all(
                    isinstance(endpoints[r], BufferCache)
                    and r.endswith(".buffer")
                    or isinstance(endpoints[r], Storage)
                    and endpoints[r].kind in ("buffer", "register")
                    for r in canonical
                ),
                "compute access requires explicit buffer or register residency",
            )
            for port in selected:
                require(port.id not in port_access, f"{port.id}: duplicate compute port binding")
                require(
                    all(set(port.accesses) <= set(p.accesses) for p in targets),
                    f"{unit}: incompatible operand port direction",
                )
                port_access[port.id] = canonical
                covered.add(port.component)
        require(covered == compute_ids, "compute_access must define exactly all compute instances")
        parsed_access = {}
        for unit in sorted(compute_ids):
            for port in components[unit].ports:
                port_access.setdefault(port.id, ())
            parsed_access[unit] = tuple(
                dict.fromkeys(
                    endpoint for port in components[unit].ports for endpoint in port_access[port.id]
                )
            )
        generated_pools = port_pools(bandwidth_ports, components, owners)
        for port_pool in generated_pools:
            for legacy in raw.get("shared_bandwidth", []):
                require(set(port_pool["links"]) != set(legacy["links"]),
                        "same link set declared in both a storage port and legacy shared_bandwidth")
        shared = []
        for item in sequence(raw.get("shared_bandwidth", []) + generated_pools, "shared_bandwidth"):
            fields(item, ("id", "links", "bandwidth"), ("model",))
            refs = names(item["links"], "shared links")
            require(
                bool(refs) and set(refs) <= links.keys(), "shared bandwidth references unknown/empty links"
            )
            from archsearch.models.transfer.bandwidth import validate_model

            model = validate_model(item.get("model"), refs)
            shared.append(
                SharedBandwidth(name(item["id"]), refs, Bandwidth.from_dict(item["bandwidth"]), model)
            )
        unique(shared, "shared bandwidth")
        return cls(
            name(raw["id"]),
            MappingProxyType(components),
            MappingProxyType(endpoints),
            MappingProxyType(parsed_access),
            tuple(shared),
            MappingProxyType(ports),
            MappingProxyType(resolved),
            MappingProxyType(link_ports),
            MappingProxyType(port_access),
            MappingProxyType(groups),
            MappingProxyType(bandwidth_ports),
        )


def fields_mapping(value, context):
    require(isinstance(value, dict), f"{context}: expected object")
    return value
