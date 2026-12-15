# ppu15: compiled C++ architecture

The generated C++ contains a constexpr architecture object and resolved numeric references.
get_architecture() returns a const reference; no JSON, Python, heap allocation or topology assembly is used.
Mutable execution state and timing simulation are not included.

Build with C++17:

    cmake -S . -B build
    cmake --build build

Library target: arch_4f8953eceee0ba521d59
Inspector target: arch_4f8953eceee0ba521d59_inspect

#include "architecture.hpp"
const auto& architecture = archsearch::generated::arch_4f8953eceee0ba521d59::get_architecture();

BufferCache endpoint capacity is selected from hybrid ranges by the workload mapping; its zero placeholder is not a physical capacity.
Native API 2: rebuild callers and libraries together. Check bandwidth_modeled and latency_modeled before using Register access costs; optional register attributes also carry present flags.
The companion JSON is provenance/editing input only, not a C++ runtime dependency.
