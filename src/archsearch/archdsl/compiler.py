"""ArchDSL expands component templates; Architecture remains the semantic validator."""

from copy import deepcopy

from archsearch.architecture.model import Architecture
from archsearch.validation import fields, name, require, sequence


def overlay(base, attributes):
    """Recursively override objects; arrays and scalar values replace the old value."""
    result = deepcopy(base)
    for key, value in attributes.items():
        if isinstance(value, dict) and isinstance(result.get(key), dict):
            result[key] = overlay(result[key], value)
        else:
            result[key] = deepcopy(value)
    return result


def compile_architecture(raw):
    """Expand hierarchy into physical components while retaining group/port metadata."""
    require(isinstance(raw, dict), "architecture DSL: expected object")
    if raw.get("schema") == "archsearch.architecture.v1":
        expanded = deepcopy(raw)
        return expanded, Architecture.from_dict(expanded)
    fields(
        raw,
        ("schema", "id", "templates", "instances", "compute_access"),
        ("description",),
        context="ArchDSL",
    )
    require(raw["schema"] == "archsearch.archdsl.v1", "unsupported ArchDSL schema")
    templates = raw["templates"]
    require(isinstance(templates, dict), "templates: expected object")
    for key, value in templates.items():
        name(key, "template")
        require(
            isinstance(value, dict) and "type" in value and "id" not in value,
            f"{key}: template requires type and must not declare instance id",
        )
    components, access, groups, aliases = [], {}, {}, {}

    def qualified(prefix, reference):
        reference = name(reference, "reference")
        require(not reference.startswith("."), "invalid relative reference")
        return prefix + reference

    def port_ref(scopes, ref):
        ref = name(ref, "bandwidth port reference")
        while ref.startswith("../"):
            require(len(scopes) > 1, "bandwidth port reference escapes root")
            scopes, ref = scopes[:-1], ref[3:]
        return qualified(scopes[-1], ref)

    def expand(scope, prefix="", parent=None, stack=(), scopes=("",)):
        members = []
        local_ids = set()
        for instance in sequence(scope["instances"], "instances"):
            fields(instance, ("id", "template"), ("attributes",), context="instance")
            local = name(instance["id"])
            require(":" not in local and local not in local_ids, f"duplicate/invalid instance id: {local}")
            local_ids.add(local)
            reference = name(instance["template"], "template reference")
            require(reference in templates, f"unknown template: {reference}")
            attributes = instance.get("attributes", {})
            require(isinstance(attributes, dict), "attributes: expected object")
            require(not ({"id", "type"} & attributes.keys()), "attributes cannot change id or type")
            spec = overlay(templates[reference], attributes)
            identifier = prefix + local
            members.append(identifier)
            if spec["type"] == "group":
                fields(spec, ("type", "instances", "ports", "compute_access"), ("max_resident_tasks",))
                require(reference not in stack, f"recursive group template: {reference}")
                require(identifier not in groups, f"duplicate group id: {identifier}")
                groups[identifier] = dict(template=reference, parent=parent, members=[])
                if "max_resident_tasks" in spec:
                    groups[identifier]["max_resident_tasks"] = spec["max_resident_tasks"]
                nested = expand(spec, identifier + ".", identifier, stack + (reference,), scopes + (identifier + ".",))
                groups[identifier]["members"] = nested
                require(isinstance(spec["ports"], dict), "group ports: expected object")
                for port, target in spec["ports"].items():
                    require(":" not in name(port), "group port name cannot contain :")
                    aliases[identifier + ":" + port] = qualified(identifier + ".", target)
            else:
                spec["id"] = identifier
                if spec["type"] == "interconnect":
                    spec["src"] = qualified(prefix, spec.get("src"))
                    spec["dst"] = qualified(prefix, spec.get("dst"))
                if spec["type"] != "interconnect":
                    ports = spec.get("ports", {})
                    require(isinstance(ports, dict), "storage ports must be an object")
                    for port in ports.values():
                        fields(port, ("links", "policy", "bandwidth"), ("parameters",))
                        port["links"] = [port_ref(scopes, ref) for ref in sequence(port["links"], "port links")]
                        parameters = port.get("parameters", {})
                        require(isinstance(parameters, dict), "port parameters must be an object")
                        if "units" in parameters:
                            require(isinstance(parameters["units"], dict), "port units must be an object")
                            parameters["units"] = {port_ref(scopes, link): port_ref(scopes, unit)
                                                   for link, unit in parameters["units"].items()}
                components.append(spec)
        require(isinstance(scope["compute_access"], dict), "compute_access: expected object")
        for unit, endpoints in scope["compute_access"].items():
            key = qualified(prefix, unit)
            require(key not in access, f"duplicate compute access: {key}")
            access[key] = [qualified(prefix, ref) for ref in sequence(endpoints, "compute_access")]
        return members

    expand(raw)
    expanded = dict(
        schema="archsearch.architecture.v1",
        id=raw["id"],
        components=components,
        compute_access=access,
    )
    if "description" in raw:
        expanded["description"] = raw["description"]
    if groups:
        expanded.update(groups=groups, port_aliases=aliases)
    return expanded, Architecture.from_dict(expanded)
