#include "multiboot.hpp"

#include <cassert>
#include <cstdint>
#include <limits>
#include <vector>

using bmb::x86::MultibootMemoryRegion;
using bmb::x86::parse_multiboot1_memory_map;

namespace {
void append_u32(std::vector<std::uint8_t>& out, std::uint32_t v) {
    for (unsigned i = 0; i < 4; ++i) out.push_back(static_cast<std::uint8_t>(v >> (i * 8)));
}
void append_u64(std::vector<std::uint8_t>& out, std::uint64_t v) {
    for (unsigned i = 0; i < 8; ++i) out.push_back(static_cast<std::uint8_t>(v >> (i * 8)));
}
void append_entry(std::vector<std::uint8_t>& out, std::uint64_t base,
                  std::uint64_t length, std::uint32_t type,
                  std::uint32_t extra_bytes = 0) {
    append_u32(out, 20 + extra_bytes);
    append_u64(out, base);
    append_u64(out, length);
    append_u32(out, type);
    for (std::uint32_t i = 0; i < extra_bytes; ++i) out.push_back(0xA5);
}
} // namespace

int main() {
    std::vector<std::uint8_t> bytes;
    append_entry(bytes, 0x100000, 0x3F00000, 1);
    append_entry(bytes, 0x4000000, 0x100000, 2, 4); // extended record

    std::vector<MultibootMemoryRegion> regions{{7, 8, 9}};
    assert(parse_multiboot1_memory_map(bytes, regions));
    assert(regions.size() == 2);
    assert(regions[0].base == 0x100000 && regions[0].length == 0x3F00000);
    assert(regions[0].type == 1 && regions[1].type == 2);

    // Too-small record header.
    const std::vector<std::uint8_t> too_small{19, 0, 0, 0};
    auto unchanged = regions;
    assert(!parse_multiboot1_memory_map(too_small, regions));
    assert(regions.size() == unchanged.size() && regions[0].base == unchanged[0].base);

    // Truncated record payload.
    const std::vector<std::uint8_t> truncated{20, 0, 0, 0, 1, 2, 3};
    assert(!parse_multiboot1_memory_map(truncated, regions));

    // base + length overflow must be rejected.
    std::vector<std::uint8_t> overflow;
    append_entry(overflow, std::numeric_limits<std::uint64_t>::max() - 3, 8, 1);
    assert(!parse_multiboot1_memory_map(overflow, regions));

    // Empty map is not a usable firmware memory map.
    assert(!parse_multiboot1_memory_map({}, regions));
    return 0;
}
