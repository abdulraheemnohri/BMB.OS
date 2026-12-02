#include "boot_memory.hpp"

#include <cassert>
#include <cstdint>
#include <limits>
#include <vector>

using namespace bmb::x86;

int main() {
    const std::vector<BootPhysicalRange> modules{
        {0x800000, 0x200000},
        {0xA00000, 0x100000}
    };
    BootMemoryLayout layout{
        {0x100000, 0x180000},  // kernel image + BSS
        {0x280000, 0x1000},    // Multiboot info
        {0x281000, 0x2000},    // mmap payload
        {0x283000, 0x20},      // module descriptor table
        modules,
        {0xE0000000, 0x100000} // framebuffer
    };

    std::vector<PhysicalMemoryReservation> reservations{{0xDEAD, 0x100}};
    assert(build_boot_memory_reservations(layout, 0x100000000ULL, reservations));
    assert(reservations.size() == 8);
    assert(reservations[0].base == 0 && reservations[0].length == 0x100000);
    assert(reservations[1].base == 0x100000 && reservations[1].length == 0x180000);
    assert(reservations[2].base == 0x280000 && reservations[2].length == 0x1000);
    assert(reservations[3].base == 0x281000 && reservations[3].length == 0x2000);
    assert(reservations[4].base == 0x283000 && reservations[4].length == 0x20);
    assert(reservations[5].base == 0xE0000000 && reservations[5].length == 0x100000);
    assert(reservations[6].base == 0x800000 && reservations[6].length == 0x200000);
    assert(reservations[7].base == 0xA00000 && reservations[7].length == 0x100000);

    std::vector<PhysicalMemoryReservation> clipped;
    BootMemoryLayout edge{
        {0xFFF000, 0x3000}, {}, {}, {}, {}, {0x20000000, 0x1000}
    };
    assert(build_boot_memory_reservations(edge, 0x1000000, clipped));
    assert(clipped.size() == 3);
    assert(clipped[1].base == 0xFFF000 && clipped[1].length == 0x1000);
    assert(clipped[2].base == 0x20000000 || clipped[2].length == 0); // outside limit omitted
    // Framebuffer lies outside the limit, so only low memory and kernel remain.
    assert(clipped.size() == 2);

    std::vector<PhysicalMemoryReservation> unchanged{{0xAA, 0xBB}};
    BootMemoryLayout invalid{
        {std::numeric_limits<std::uint64_t>::max() - 1, 8}, {}, {}, {}, {}, {}
    };
    assert(!build_boot_memory_reservations(invalid, 0x100000000ULL, unchanged));
    assert(unchanged.size() == 1 && unchanged[0].base == 0xAA);

    BootMemoryLayout no_kernel{};
    assert(!build_boot_memory_reservations(no_kernel, 0x100000000ULL, unchanged));
    assert(unchanged.size() == 1 && unchanged[0].base == 0xAA);
    return 0;
}
