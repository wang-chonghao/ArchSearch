#ifndef ARCHSEARCH_NATIVE_TYPES_V2_HPP
#define ARCHSEARCH_NATIVE_TYPES_V2_HPP

#include <array>
#include <cstddef>
#include <cstdint>
#include <string_view>

namespace archsearch::native {
inline constexpr std::uint32_t none = UINT32_MAX;
template<class T> struct View {
    const T* data;
    std::size_t size;
    constexpr const T& operator[](std::size_t i) const noexcept { return data[i]; }
    constexpr const T* begin() const noexcept { return data; }
    constexpr const T* end() const noexcept { return size ? data + size : data; }
};
template<class T, std::size_t N>
constexpr View<T> view(const std::array<T, N>& data) noexcept { return {data.data(), N}; }

enum class ComponentKind { Compute, Storage, Register, BufferCache, Link };
enum class StorageKind { Buffer, Memory, Cache, Register };
enum class PortKind { Compute, Storage, Link };
enum class Unit { Flops, ElementOps };
enum class Policy { None, WritebackHit, AllocateMiss, WritethroughHit, WritethroughMiss };
enum class ResourceKind { Compute, Storage, SharedStorage, Link, SharedLink };
enum class MemberKind { Component, Group };
enum Access : std::uint8_t { Read = 1, Write = 2 };
struct Bandwidth { double read, write; bool shared; double total; };
template<class T> struct Optional { bool present; T value; };
struct Range { std::uint64_t minimum, maximum; };
struct Capability { std::string_view operation; double rate; Unit unit; };
struct Compute { std::uint32_t component; View<Capability> capabilities; };
struct Storage {
    std::string_view id;
    std::uint32_t component;
    StorageKind kind;
    std::uint64_t capacity;
    Bandwidth bandwidth;
    double latency_seconds;
    Policy hit, miss;
    // A partitioned endpoint obtains its selected capacity from runtime mapping.
    std::uint32_t hybrid;
    bool bandwidth_modeled, latency_modeled;
    Optional<std::uint64_t> word_bytes, allocation_granularity_bytes;
};
struct Hybrid {
    std::uint32_t component, buffer_storage, cache_storage;
    std::uint64_t capacity;
    Range buffer_range, cache_range;
    bool has_shared_bandwidth;
    Bandwidth shared_bandwidth;
};
struct Link {
    std::uint32_t component, source_storage, destination_storage, source_port, destination_port;
    Bandwidth bandwidth;
    double latency_seconds;
};
struct Component { std::string_view id; ComponentKind kind; std::uint32_t index; };
struct Resource { std::string_view id; ResourceKind kind; std::uint32_t index; };
struct Port {
    std::string_view id;
    std::uint32_t component;
    PortKind kind;
    std::uint8_t access;
    std::uint32_t storage;
    View<std::uint32_t> resources;
};
struct PortAlias { std::string_view id; std::uint32_t port; };
struct ComputeAccess { std::uint32_t port, storage; };
struct SharedBandwidth { std::string_view id; Bandwidth bandwidth; View<std::uint32_t> links; };
struct Member { MemberKind kind; std::uint32_t index; };
struct Group { std::string_view id, template_name; std::uint32_t parent; View<Member> members; };
struct Architecture {
    std::uint32_t api_version;
    std::string_view id;
    View<Component> components;
    View<Compute> computes;
    View<Storage> storages;
    View<Hybrid> hybrids;
    View<Link> links;
    View<Resource> resources;
    View<Port> ports;
    View<PortAlias> aliases;
    View<ComputeAccess> compute_access;
    View<SharedBandwidth> shared_bandwidth;
    View<Group> groups;
};
// Descriptions only: mutable cache/queue/occupancy state belongs to each simulation run.
} // namespace archsearch::native

#endif
