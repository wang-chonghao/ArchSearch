"""Resolve lightweight storage bandwidth ports once, at architecture loading."""
from copy import deepcopy
from archsearch.validation import fields, name, names, number, require


def extract_ports(raw):
    document = deepcopy(raw)
    configs = {}
    for component in document["components"]:
        if "ports" not in component:
            continue
        require(component["type"] in ("memory", "cache", "buffer", "buffer_cache", "register"),
                "bandwidth ports require a storage component")
        ports = component.pop("ports")
        require(isinstance(ports, dict), "storage ports must be an object")
        for key, port in ports.items():
            name(key)
            require(":" not in key, "bandwidth port name cannot contain :")
            fields(port, ("bandwidth", "policy", "links"), ("parameters",))
            number(port["bandwidth"], "port total bandwidth")
            refs = names(port["links"], "port links")
            require(bool(refs), "bandwidth port needs links")
            configs[component["id"] + ":" + key] = (component["id"], port)
    return document, configs


def port_pools(configs, components, owners):
    pools, claimed = [], set()
    for identifier, (owner, port) in configs.items():
        units = {}
        for ref in port["links"]:
            link = components.get(ref)
            require(link is not None and getattr(link, "src", None) is not None, "unknown port link: " + ref)
            endpoints = [link.src, link.dst]
            def belongs(endpoint):
                return endpoint == owner or endpoint in (owner + ".buffer", owner + ".cache")
            require(any(map(belongs, endpoints)), f"{identifier}: link {ref} does not touch storage")
            require((owner, ref) not in claimed, f"{owner}: link belongs to multiple bandwidth ports: {ref}")
            claimed.add((owner, ref))
            # A buffer-cache internal link has both endpoints on this owner.
            peer = next((endpoint for endpoint in endpoints if not belongs(endpoint)), owner)
            peer_owner = peer if peer in components else peer.rsplit(".", 1)[0]
            units[ref] = owners.get(peer_owner, peer_owner)
        parameters = deepcopy(port.get("parameters", {}))
        require(isinstance(parameters, dict), "port parameters must be an object")
        require("kind" not in parameters, "port policy cannot be overridden")
        parameters.setdefault("units", units)
        parameters["kind"] = port["policy"]
        rate = port["bandwidth"]
        pools.append(dict(id=identifier, links=list(port["links"]),
            bandwidth=dict(read=rate, write=rate, shared=True, total=rate), model=parameters))
    return pools
