#pragma once

#include "physical_memory.hpp"

#include <cstdint>
#include <span>
#include <vector>

namespace bmb::x86 {

// Physical half-open range supplied by the boot protocol or linker.
struct BootPhysicalRange {
    std::uint64_t base{};
    std::uint64_t length{};
};

struct BootMemoryLayout {
    BootPhysicalRange kernel_image;
    BootPhysicalRange multiboot_info;
    BootPhysicalRange multiboot_mmap;
    BootPhysicalRange module_descriptors;
    std::span<const BootPhysicalRange> module_payloads;
    BootPhysicalRange framebuffer;
};

// Builds an explicit reservation list. The first MiB is always reserved for
// real-mode/firmware compatibility. Optional zero-length ranges are ignored.
// Non-empty ranges are clipped to physical_limit after overflow validation.
// The kernel image must be present. On invalid input, out remains unchanged.
//
// This function consumes metadata only; it never dereferences physical memory.
bool build_boot_memory_reservations(
    const BootMemoryLayout& layout,
    std::uint64_t physical_limit,
    std::vector<PhysicalMemoryReservation>& out);

} // namespace bmb::x86
