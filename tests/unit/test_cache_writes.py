import unittest

from archsearch.architecture.model import Architecture
from archsearch.components.models import Storage
from archsearch.workload import Program
from archsearch.simulation.bandwidth_engine import simulate_bandwidth


def case(policy="write_back", allocation="fetch_on_write", ops="wr", *, capacity=64,
         partial=False, transaction=False, second=False):
    bw = dict(read=64e6, write=64e6, shared=True, total=64e6)
    components = [dict(id=k, type=t, capacity_bytes=1024, bandwidth=bw)
                  for k, t in [("mem", "memory"), ("buf", "buffer")]]
    components.append(dict(id="c", type="cache", capacity_bytes=capacity, bandwidth=bw,
                           write_policy=policy, write_allocate_policy=allocation))
    path = ["mem", "c", "buf"]
    if second:
        components.append(dict(id="outer", type="cache", capacity_bytes=128, bandwidth=bw,
                               write_policy="write_back", write_allocate_policy="fetch_on_write"))
        path.insert(1, "outer")
    routes = {}
    for name, seq in [("load", path), ("store", path[::-1])]:
        routes[name] = []
        for a, b in zip(seq, seq[1:]):
            link = a + "_" + b
            components.append(dict(id=link, type="interconnect", src=a, dst=b, bandwidth=bw, latency_seconds=0))
            routes[name].append(link)
    if transaction:
        components[0]["ports"] = dict(bus=dict(bandwidth=64e6, policy="token_bucket",
            links=["mem_c","c_mem"], parameters=dict(mode="transaction", burst_bytes=128,
            cache_line_bytes=64, transaction_bytes=32, max_outstanding=2, response_latency_seconds=0)))
    arch = Architecture.from_dict(dict(schema="archsearch.architecture.v1", id="cache",
                                       components=components, compute_access={}))
    p = Program("stores")
    mem = p.role("mem", Storage, kind="memory")
    buf = p.role("buf", Storage, kind="buffer")
    load = p.route("load", mem, buf, access="read")
    store = p.route("store", buf, mem, access="write")
    x = p.tensor("x", (32,), "fp32", mem, initialized=True, cache_tile_shape=(16,) if partial else None)
    tmp = p.tensor("tmp", (16,), "fp32", buf, initialized=True)
    for op in ops:
        if op == "p":
            p.copy(x[:8], tmp[:8], route=load)
        elif op == "r":
            p.copy(x[:16], tmp, route=load)
        elif op == "b":
            p.copy(x[16:], tmp, route=load)
        else:
            n = 8 if partial else 16
            p.copy(tmp[:n], x[:n], route=store)
    return p.compile(arch, dict(roles={"mem": "mem", "buf": "buf"}, routes=routes))


def traffic(result, link):
    return result["resources"].get("link:" + link + ":shared", {}).get("bytes", 0)


class CacheWrites(unittest.TestCase):
    def test_warm_write(self):
        for policy, reads, writes in [("write_evict",128,64), ("write_through",64,64), ("write_back",64,0)]:
            result = case(policy, "no_write_allocate", "rwr").run()
            self.assertEqual(traffic(result, "mem_c"), reads)
            self.assertEqual(traffic(result, "c_mem"), writes)
            self.assertEqual(result["caches"]["c"]["write_hits"], 1)

    def test_cold_allocate_and_bypass(self):
        for policy, allocate, reads, writes in [
            ("write_through","fetch_on_write",0,64), ("write_back","fetch_on_write",0,0),
            ("write_back","no_write_allocate",64,64), ("write_through","no_write_allocate",64,64)]:
            result = case(policy, allocate).run()
            self.assertEqual(traffic(result, "mem_c"), reads)
            self.assertEqual(traffic(result, "c_mem"), writes)
        result = case(capacity=32).run()
        self.assertEqual(traffic(result, "c_mem"), 64)
        self.assertEqual(result["caches"]["c"]["dirty_bytes"], 0)

    def test_partial_fetch_then_dirty_eviction(self):
        for partial in [False, True]:
            compiled = case(ops="wrb", partial=partial)
            result = compiled.run()
            self.assertEqual(traffic(result, "mem_c"), 128 if partial else 64)
            self.assertEqual(traffic(result, "c_mem"), 64)
            self.assertEqual(result["caches"]["c"]["writeback_bytes"], 64)
            self.assertAlmostEqual(result["microseconds"], 5.5 if partial else 5)
            self.assertEqual(result["seconds"], compiled.run(retain_trace=False)["seconds"])
            self.assertEqual(result["seconds"], simulate_bandwidth(compiled.plan, event_mode="eager")["seconds"])

    def test_token_accounting_and_nested_writeback(self):
        result = case(ops="wb", transaction=True, partial=True).run()
        self.assertEqual(result["transaction_controllers"]["mem:bus"]["issued"], 6)
        self.assertEqual(result["transaction_controllers"]["mem:bus"]["outstanding"], 0)
        result = case(ops="wb", second=True).run()
        self.assertEqual(traffic(result, "c_outer"), 64)
        self.assertEqual(traffic(result, "outer_mem"), 0)
        self.assertEqual(result["caches"]["outer"]["dirty_bytes"], 64)

    def test_partial_read_fills_whole_tile_and_partial_hit_needs_no_fetch(self):
        result = case(ops="pwr", partial=True).run()
        self.assertEqual(traffic(result, "mem_c"), 64)
        self.assertEqual(traffic(result, "c_buf"), 96)
        self.assertEqual(result["caches"]["c"]["fetch_bytes"], 0)
        self.assertEqual(result["caches"]["c"]["hits"], 1)

    def test_default_and_legacy_behavior(self):
        from archsearch.components.models import parse_component
        from archsearch.models.cache.strategies import default_policies
        raw = dict(type="cache", id="cache", capacity_bytes=128,
                   bandwidth=dict(read=1, write=1, shared=False))
        cache = parse_component(raw, default_policies())
        self.assertEqual((cache.replacement_policy, cache.write_policy, cache.write_allocate_policy),
                         ("lru", "write_evict", "no_write_allocate"))
        raw.update(hit_policy="writeback_hit", miss_policy="allocate_miss")
        legacy = parse_component(raw, default_policies())
        self.assertEqual(legacy.replacement_policy, "always_miss")
        self.assertEqual(legacy.write_policy, "write_evict")

    def test_invalid_options(self):
        for policy, allocate in [("write_evict","fetch_on_write"), ("other","no_write_allocate"),
                                 ("write_back","lazy_fetch_on_read")]:
            with self.assertRaises(ValueError):
                case(policy, allocate)
