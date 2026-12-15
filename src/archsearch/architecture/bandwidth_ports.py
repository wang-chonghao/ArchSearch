"""Resolve lightweight storage bandwidth ports once, at architecture loading."""
from copy import deepcopy
from dataclasses import dataclass

from archsearch.components.bandwidth import Bandwidth
from archsearch.models.transfer.bandwidth import validate_model
from archsearch.validation import fields, name, names, number, require, sequence
from archsearch.components.models import BufferCache, Interconnect


@dataclass(frozen=True)
class BandwidthPort:
    id: str
    links: tuple[str, ...]
    bandwidth: Bandwidth
    model: dict | None


def extract_ports(raw):
    document = deepcopy(raw)
    configs = {}
    for component in sequence(document["components"], "components"):
        require(isinstance(component, dict), "component must be an object")
        if "ports" not in component:
            continue
        require(component.get("type") in ("memory", "cache", "buffer", "buffer_cache", "register"),
                "bandwidth ports require a storage component")
        name(component.get("id"))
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


def compile_ports(configs, components, owners):
    ports, claimed = {}, set()
    for identifier, (owner, port) in configs.items():
        units = {}
        for ref in port["links"]:
            link = components.get(ref)
            require(isinstance(link, Interconnect), "unknown port link: " + ref)
            endpoints = [link.src, link.dst]
            def belongs(endpoint):
                return endpoint == owner or (isinstance(components[owner], BufferCache)
                                             and endpoint in (owner + ".buffer", owner + ".cache"))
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
        if port["policy"] == "per_request":
            require(not parameters, "per_request does not accept policy parameters")
            parameters = None
        else:
            parameters.setdefault("units", units)
            parameters["kind"] = port["policy"]
        rate = port["bandwidth"]
        links = tuple(port["links"])
        ports[identifier] = BandwidthPort(
            identifier, links, Bandwidth(rate, rate, True, rate), validate_model(parameters, links)
        )
    return ports
