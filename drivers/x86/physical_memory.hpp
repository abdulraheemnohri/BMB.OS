#pragma once

#include "multiboot.hpp"

#include <cstdint>
#include <span>
#include <vector>

namespace bmb::x86 {

// Half-open physical address interval [base, base + length).
struct PhysicalMemoryRange {
    std::uint64_t base{};
    std::uint64_t length{};
};

// A range that must never be returned as allocatable RAM. Callers should
// reserve the kernel image, Multiboot structures/map, modules, framebuffer,
// firmware-owned memory and any other live boot-time objects.
struct PhysicalMemoryReservation {
    std::uint64_t base{};
    std::uint64_t length{};
};

// Uses only Multiboot type-1 RAM, clips to physical_limit, merges overlaps,
// and subtracts reservations. Zero-length ranges are ignored. Caller must
// establish that Multiboot data is mapped and bounded. No physical addresses
// are dereferenced. On invalid arithmetic, out is unchanged.
bool build_usable_physical_ranges(
    std::span<const MultibootMemoryRegion> firmware_regions,
    std::span<const PhysicalMemoryReservation> reservations,
    std::uint64_t physical_limit,
    std::vector<PhysicalMemoryRange>& out);

} // namespace bmb::x86
