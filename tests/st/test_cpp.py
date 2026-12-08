import json
from pathlib import Path
import re
import shutil
import subprocess
import tempfile
import unittest

from archsearch.architecture.instance import ArchitectureInstance
from archsearch.generator import generate
from tests.helpers import ROOT, example


COMMON = r"""
#include "architecture.hpp"
#include <cassert>
#include <cmath>
#include <cstdlib>
#include <new>
#include <string_view>
#include <iostream>
static std::size_t allocations = 0;
void* operator new(std::size_t n) { ++allocations; if (auto p=std::malloc(n?n:1)) return p; throw std::bad_alloc(); }
void operator delete(void* p) noexcept { std::free(p); }
void operator delete(void* p, std::size_t) noexcept { std::free(p); }
using namespace archsearch::native;
void check(const Architecture& a) {
    assert(a.api_version == 2);
    for (const auto& c : a.computes) {
        assert(c.component < a.components.size);
        for (const auto& op : c.capabilities) assert(op.rate > 0);
    }
    for (const auto& s : a.storages) {
        assert(s.component < a.components.size);
        assert(s.latency_seconds >= 0);
        if (s.hybrid == none) assert(s.capacity > 0);
        else { assert(s.hybrid < a.hybrids.size); assert(s.capacity == 0); }
    }
    for (const auto& link : a.links) {
        assert(link.source_storage < a.storages.size && link.destination_storage < a.storages.size);
        assert(link.source_storage != link.destination_storage);
        assert(a.ports[link.source_port].storage == link.source_storage);
        assert(a.ports[link.destination_port].storage == link.destination_storage);
    }
    for (const auto& port : a.ports) {
        assert(port.component < a.components.size);
        if (port.kind == PortKind::Storage) assert(port.storage < a.storages.size);
        else assert(port.storage == none);
        for (auto ref : port.resources) assert(ref < a.resources.size);
    }
    for (const auto& alias : a.aliases) assert(alias.port < a.ports.size);
    for (const auto& access : a.compute_access) {
        assert(a.ports[access.port].kind == PortKind::Compute);
        assert(a.storages[access.storage].kind == StorageKind::Buffer || a.storages[access.storage].kind == StorageKind::Register);
    }
    for (const auto& pool : a.shared_bandwidth)
        for (auto link : pool.links) assert(link < a.links.size);
    for (const auto& g : a.groups) {
        assert(g.parent == none || g.parent < a.groups.size);
        for (const auto& m : g.members)
            assert(m.index < (m.kind == MemberKind::Group ? a.groups.size : a.components.size));
    }
}
"""


class CppGenerationTests(unittest.TestCase):
    def test_deterministic_cpp_and_python_inspection(self):
        with tempfile.TemporaryDirectory() as folder:
            first, second = Path(folder) / "one", Path(folder) / "two"
            for path in (first, second):
                generate(ROOT / "ArchDSL/two_ce.json", path, backend="cpp")
            self.assertEqual(
                {p.name: p.read_bytes() for p in first.iterdir()},
                {p.name: p.read_bytes() for p in second.iterdir()},
            )
            self.assertEqual(len(ArchitectureInstance.load(first).architecture.groups), 6)

    def test_cpp_artifact_integrity_is_checked(self):
        with tempfile.TemporaryDirectory() as folder:
            target = Path(folder) / "native"
            generate(ROOT / "ArchDSL/synthetic.json", target, backend="cpp")
            (target / "architecture.cpp").write_text("// changed")
            with self.assertRaisesRegex(ValueError, "artifact changed"):
                ArchitectureInstance.load(target)

    def test_unrepresentable_capacity_and_unknown_backend_fail_before_publish(self):
        with tempfile.TemporaryDirectory() as folder:
            source = Path(folder) / "huge.json"
            data = example()[0]
            next(c for c in data["components"] if c["type"] == "memory")["capacity_bytes"] = 2**64
            source.write_text(json.dumps(data), encoding="utf-8")
            target = Path(folder) / "bad"
            with self.assertRaisesRegex(ValueError, "uint64"):
                generate(source, target, backend="cpp")
            self.assertFalse(target.exists())
            with self.assertRaisesRegex(ValueError, "backend"):
                generate(source, target, backend="unknown")
            self.assertFalse(target.exists())


@unittest.skipUnless(shutil.which("g++"), "native compiler unavailable; run this suite in WSL")
class NativeCppTests(unittest.TestCase):
    def compile_and_run(self, fixture, assertions):
        with tempfile.TemporaryDirectory() as folder:
            generated = Path(folder) / "generated"
            generate(fixture, generated, backend="cpp")
            namespace = re.search(r"namespace ([\w:]+)", (generated / "architecture.hpp").read_text())[1]
            # Deliberately copy only C++ files: JSON and Python are absent at build/run time.
            isolated = Path(folder) / "isolated"
            isolated.mkdir()
            for name in ("architecture.cpp", "architecture.hpp", "native_types.hpp"):
                shutil.copy2(generated / name, isolated / name)
            main = (
                COMMON
                + "\nint main() {\n"
                + f"""
                auto before=allocations;
                const auto& a = {namespace}::get_architecture();
                const auto& b = {namespace}::get_architecture();
                assert(&a == &b && allocations == before);
                check(a);
                {assertions}
                std::cout << "native verified\\n";
            }}
            """
            )
            (isolated / "test.cpp").write_text(main)
            command = [
                "g++",
                "-std=c++17",
                "-Wall",
                "-Wextra",
                "-Werror",
                "-pedantic",
                "architecture.cpp",
                "test.cpp",
                "-o",
                "test",
            ]
            built = subprocess.run(command, cwd=isolated, capture_output=True, text=True)
            self.assertEqual(built.returncode, 0, built.stderr)
            result = subprocess.run([str(isolated / "test")], cwd=isolated, capture_output=True, text=True)
            self.assertEqual(result.returncode, 0, result.stderr)
            self.assertEqual(result.stdout.strip(), "native verified")

    def test_ppu15_parameters_and_connections(self):
        self.compile_and_run(
            ROOT / "ArchDSL/ppu15.json",
            r"""
            assert(a.components.size==619 && a.computes.size==156 && a.links.size==334);
            assert(a.groups.size==49 && a.storages.size==129 && a.hybrids.size==0);
            assert(a.shared_bandwidth.size==1 && a.shared_bandwidth[0].links.size==20);
            std::size_t l2count=0, fp16=0, tsm=0, registers=0;
            for (const auto& s:a.storages) {
                if(s.kind==StorageKind::Register) {
                    ++registers; assert(s.capacity==524288);
                    assert(!s.bandwidth_modeled && !s.latency_modeled);
                    assert(s.word_bytes.present && s.word_bytes.value==4);
                    assert(!s.allocation_granularity_bytes.present);
                    assert(a.components[s.component].kind==ComponentKind::Register);
                }
                if(s.id=="hbm") { assert(s.capacity==154618822656ULL); assert(s.bandwidth.total==3.2e12); }
                if(s.id.find(".l2")!=std::string_view::npos) {
                    ++l2count; assert(s.capacity==1572864);
                    assert(s.bandwidth.total==1024*1.3e9 && s.bandwidth.write==256*1.3e9);
                    assert(std::abs(s.latency_seconds-30/1.3e9)<1e-20);
                    assert(s.hit==Policy::WritethroughHit && s.miss==Policy::WritethroughMiss);
                }
                if(s.id.find(".tsm")!=std::string_view::npos) { ++tsm; assert(s.capacity==262144); }
            }
            for(const auto& c:a.computes) for(const auto& op:c.capabilities)
                if(op.operation=="matmul.float16.float32") { ++fp16; assert(op.rate==8192*1.3e9); assert(op.unit==Unit::Flops); }
            assert(l2count==10 && fp16==39 && tsm==39 && registers==39);
        """,
        )

    def test_hybrid_and_independent_bandwidth(self):
        self.compile_and_run(
            ROOT / "ArchDSL/synthetic.json",
            r"""
            assert(a.hybrids.size==1 && a.groups.size==0);
            const auto& h=a.hybrids[0];
            assert(h.capacity==16384 && h.buffer_range.minimum==4096 && h.cache_range.maximum==12288);
            assert(a.storages[h.buffer_storage].hybrid==0 && a.storages[h.cache_storage].hybrid==0);
            assert(h.has_shared_bandwidth && h.shared_bandwidth.total==64e9);
            bool found=false;
            for(const auto& s:a.storages) if(s.id=="buffer.scratch") {
                found=true; assert(!s.bandwidth.shared && s.bandwidth.read==64e9 && s.bandwidth.write==32e9);
            }
            assert(found);
        """,
        )

    def test_nested_groups_alias_and_resource_identity(self):
        self.compile_and_run(
            ROOT / "ArchDSL/two_ce.json",
            r"""
            assert(a.groups.size==6);
            bool found=false;
            for(const auto& alias:a.aliases) if(alias.id=="ce0:cu0_tsm") {
                found=true; const auto& port=a.ports[alias.port];
                assert(port.id=="ce0.cu0.tsm:data");
                assert(a.storages[port.storage].id=="ce0.cu0.tsm");
                assert(port.resources.size==1);
                assert(a.resources[port.resources[0]].id=="storage:ce0.cu0.tsm");
            }
            assert(found);
        """,
        )

    def test_configured_register_access_and_optional_flags(self):
        with tempfile.TemporaryDirectory() as folder:
            source = Path(folder) / "register.json"
            data = dict(
                schema="archsearch.architecture.v1",
                id="register",
                components=[
                    dict(
                        id="rf",
                        type="register",
                        capacity_bytes=256,
                        word_bytes=4,
                        allocation_granularity_bytes=32,
                        latency_seconds=0,
                        bandwidth=dict(read=1000, write=500, shared=True, total=1000),
                    )
                ],
                compute_access={},
            )
            source.write_text(json.dumps(data), encoding="utf-8")
            self.compile_and_run(
                source,
                r"""
                const auto& r = a.storages[0];
                assert(r.kind == StorageKind::Register && r.capacity == 256);
                assert(r.bandwidth_modeled && r.bandwidth.total == 1000 && r.bandwidth.write == 500);
                assert(r.latency_modeled && r.latency_seconds == 0);
                assert(r.word_bytes.present && r.word_bytes.value == 4);
                assert(r.allocation_granularity_bytes.present && r.allocation_granularity_bytes.value == 32);
            """,
            )

    def test_utf8_quotes_and_empty_tables(self):
        with tempfile.TemporaryDirectory() as folder:
            source = Path(folder) / "unicode.json"
            data = dict(
                schema="archsearch.architecture.v1",
                id='测试"\\\n9',
                components=[
                    dict(
                        id="buffer",
                        type="buffer",
                        capacity_bytes=1,
                        bandwidth=dict(read=1, write=0, shared=False),
                    )
                ],
                compute_access={},
            )
            source.write_text(json.dumps(data), encoding="utf-8")
            self.compile_and_run(
                source,
                r"""
                assert(a.id.size()==10 && a.id[6]=='"' && a.id[7]=='\\' && a.id[8]=='\n' && a.id[9]=='9');
                assert(a.computes.size==0 && a.links.size==0 && a.aliases.size==0);
            """,
            )

    def test_multiple_candidates_link_without_type_or_symbol_conflicts(self):
        with tempfile.TemporaryDirectory() as folder:
            paths = [Path(folder) / name for name in ("one", "two")]
            for fixture, path in zip(("synthetic", "two_ce"), paths):
                generate(ROOT / f"ArchDSL/{fixture}.json", path, backend="cpp")
            namespaces = [
                re.search(r"namespace ([\w:]+)", (p / "architecture.hpp").read_text())[1] for p in paths
            ]
            source = Path(folder) / "main.cpp"
            source.write_text(
                '#include "one/architecture.hpp"\n#include "two/architecture.hpp"\n#include <cassert>\n'
                "int main(){assert(&"
                + namespaces[0]
                + "::get_architecture()!=&"
                + namespaces[1]
                + "::get_architecture());}\n"
            )
            command = [
                "g++",
                "-std=c++17",
                str(source),
                *(str(p / "architecture.cpp") for p in paths),
                "-o",
                str(Path(folder) / "test"),
            ]
            built = subprocess.run(command, capture_output=True, text=True)
            self.assertEqual(built.returncode, 0, built.stderr)
            self.assertEqual(subprocess.run([str(Path(folder) / "test")]).returncode, 0)


if __name__ == "__main__":
    unittest.main()
