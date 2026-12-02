#include "boot_memory.hpp"

#include <algorithm>
#include <limits>

namespace bmb::x86 {
namespace {

bool append_range(BootPhysicalRange range,
                  std::uint64_t limit,
                  std::vector<PhysicalMemoryReservation>& out) {
    if (range.length == 0) return true;
    if (range.length > std::numeric_limits<std::uint64_t>::max() - range.base) {
        return false;
    }
    if (range.base >= limit) return true;
    const auto end = std::min(range.base + range.length, limit);
    if (range.base < end) out.push_back({range.base, end - range.base});
    return true;
}

} // namespace

bool build_boot_memory_reservations(
    const BootMemoryLayout& layout,
    std::uint64_t physical_limit,
    std::vector<PhysicalMemoryReservation>& out) {
    if (layout.kernel_image.length == 0) return false;

    std::vector<PhysicalMemoryReservation> result;
    result.reserve(5 + layout.module_payloads.size());

    // Keep low memory unavailable even if a malformed or unusual firmware map
    // marks part of it as type-1 usable RAM.
    if (physical_limit != 0) {
        result.push_back({0, std::min<std::uint64_t>(0x100000, physical_limit)});
    }

    if (!append_range(layout.kernel_image, physical_limit, result) ||
        !append_range(layout.multiboot_info, physical_limit, result) ||
        !append_range(layout.multiboot_mmap, physical_limit, result) ||
        !append_range(layout.module_descriptors, physical_limit, result) ||
        !append_range(layout.framebuffer, physical_limit, result)) {
        return false;
    }

    for (const auto& module : layout.module_payloads) {
        if (!append_range(module, physical_limit, result)) return false;
    }

    out.swap(result);
    return true;
}

} // namespace bmb::x86
