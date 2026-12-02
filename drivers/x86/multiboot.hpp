#pragma once

#include <cstdint>
#include <span>
#include <vector>

namespace bmb::x86 {

struct MultibootMemoryRegion {
    std::uint64_t base{};
    std::uint64_t length{};
    std::uint32_t type{}; // 1=available; all other firmware types are preserved.
};

// Parses the Multiboot 1 mmap payload (the bytes after mmap_addr/mmap_length).
// The caller must first establish that this span is mapped and in bounds.
// On failure, out is left unchanged. No physical addresses are dereferenced.
bool parse_multiboot1_memory_map(
    std::span<const std::uint8_t> payload,
    std::vector<MultibootMemoryRegion>& out);

} // namespace bmb::x86
