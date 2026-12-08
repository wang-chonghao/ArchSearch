"""Detailed operation events, created only when submission dependencies are ready."""

from archsearch.validation import require


def validate_transfer(task, specs, enabled, controllers):
    for link in task.get("links", []):
        pools = [pool for pool, spec in specs.items() if link in spec["model"]["units"]]
        for pool in pools:
            require(specs[pool]["model"]["units"][link] in enabled[pool], "request uses inactive unit")
        if any(pool in controllers for pool in pools):
            require(len(pools) == 1, "transaction hop currently requires exactly one modeled pool")


def completion_key(task, specs, controllers):
    identifier = task["id"]
    if task["kind"] == "compute":
        return identifier + ":compute"
    if task["kind"] == "transfer":
        index = len(task["links"]) - 1
        link = task["links"][index]
        transaction = any(
            pool in controllers and link in spec["model"]["units"] for pool, spec in specs.items()
        )
        return identifier + ":hop:" + str(index) + (":join" if transaction else ":latency")
    return identifier + ":submit"


def build_task_events(task, specs, controllers):
    task_id = task["id"]
    batch_nodes = {}
    prior = task_id + ":submit"
    batch_nodes[prior] = {"task": task_id, "deps": [], "duration": 0}
    if task["kind"] == "compute":
        key = task_id + ":compute"
        batch_nodes[key] = {
            "task": task_id,
            "deps": [prior],
            "duration": task["exclusive_service_seconds"],
            "compute": task["execution_resource"],
        }
        prior = key
    elif task["kind"] == "transfer":
        for index, link in enumerate(task["links"]):
            before_hop = set(batch_nodes)
            constraints = [
                c
                for c in task["potential_constraints"]
                if c["resource"] == "link:" + link or link in c.get("links", [])
            ]
            pools = [pool for pool, spec in specs.items() if link in spec["model"]["units"]]
            transaction_pools = [pool for pool in pools if pool in controllers]
            if transaction_pools:
                require(len(pools) == 1, "transaction hop currently requires exactly one modeled pool")
                pool = transaction_pools[0]
                model = specs[pool]["model"]
                line, packet = model["cache_line_bytes"], model["transaction_bytes"]
                charged = ((task["bytes"] + line - 1) // line) * line
                completions = []
                for transaction in range(charged // packet):
                    stem = task_id + ":hop:" + str(index) + ":tx:" + str(transaction)
                    gate, service, done = stem + ":admit", stem + ":service", stem + ":done"
                    batch_nodes[gate] = {
                        "task": task_id,
                        "deps": [prior],
                        "duration": 0,
                        "controller": pool,
                        "packet": packet,
                        "access": task["access"],
                        "unit": model["units"][link],
                    }
                    batch_nodes[service] = {
                        "task": task_id,
                        "deps": [gate],
                        "bytes": packet,
                        "constraints": constraints,
                        "link": link,
                        "pools": pools,
                        "access": task["access"],
                    }
                    batch_nodes[done] = {
                        "task": task_id,
                        "deps": [service],
                        "duration": task["link_latency_seconds"][link] + model["response_latency_seconds"],
                        "release": pool,
                    }
                    completions.append(done)
                prior = task_id + ":hop:" + str(index) + ":join"
                batch_nodes[prior] = {"task": task_id, "deps": completions, "duration": 0}
                for created in batch_nodes.keys() - before_hop:
                    batch_nodes[created]["hop"] = index
                continue
            gate = task_id + ":admit:" + str(index)
            batch_nodes[gate] = {
                "task": task_id,
                "deps": [prior],
                "duration": 0,
                "gate": pools,
                "link": link,
            }
            key = task_id + ":hop:" + str(index)
            batch_nodes[key] = {
                "task": task_id,
                "deps": [gate],
                "bytes": task["bytes"],
                "constraints": constraints,
                "link": link,
                "pools": pools,
                "access": task["access"],
            }
            prior = key + ":latency"
            batch_nodes[prior] = {
                "task": task_id,
                "deps": [key],
                "duration": task["link_latency_seconds"][link],
            }
            for created in batch_nodes.keys() - before_hop:
                batch_nodes[created]["hop"] = index
    return batch_nodes
