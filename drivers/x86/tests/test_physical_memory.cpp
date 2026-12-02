#include "physical_memory.hpp"

#include <cassert>
#include <cstdint>
#include <limits>
#include <vector>

using bmb::x86::MultibootMemoryRegion;
using bmb::x86::PhysicalMemoryRange;
using bmb::x86::PhysicalMemoryReservation;
using bmb::x86::build_usable_physical_ranges;

int main() {
    {
        const std::vector<MultibootMemoryRegion> firmware{
            {0x1000, 0x4000, 1}, {0x5000, 0x4000, 1},
            {0x3000, 0x1000, 2}, {0x20000, 0x1000, 1}};
        const std::vector<PhysicalMemoryReservation> reservations{
            {0x2000, 0x1000}, {0x5000, 0x2000}, {0x7000, 0x1000}};
        std::vector<PhysicalMemoryRange> usable;
        assert(build_usable_physical_ranges(firmware, reservations, 0x10000, usable));
        assert(usable.size() == 3);
        assert(usable[0].base == 0x1000 && usable[0].length == 0x1000);
        assert(usable[1].base == 0x3000 && usable[1].length == 0x2000);
        assert(usable[2].base == 0x8000 && usable[2].length == 0x1000);
    }
    {
        const std::vector<MultibootMemoryRegion> firmware{
            {0x1000, 0x9000, 1}, {0x3000, 0x1000, 1}, {0xF000, 0x4000, 1}};
        const std::vector<PhysicalMemoryReservation> reservations{
            {0x4000, 0x1000}, {0xA000, 0x1000}, {0x20000, 0x1000}};
        std::vector<PhysicalMemoryRange> usable;
        assert(build_usable_physical_ranges(firmware, reservations, 0x10000, usable));
        assert(usable.size() == 3);
        assert(usable[0].base == 0x1000 && usable[0].length == 0x3000);
        assert(usable[1].base == 0x5000 && usable[1].length == 0x5000);
        assert(usable[2].base == 0xB000 && usable[2].length == 0x5000);
    }
    {
        const std::vector<PhysicalMemoryReservation> none;
        std::vector<PhysicalMemoryRange> usable{{0xAA, 0xBB}};
        const std::vector<MultibootMemoryRegion> bad{{std::numeric_limits<std::uint64_t>::max() - 1, 8, 1}};
        assert(!build_usable_physical_ranges(bad, none, 0x10000, usable));
        assert(usable.size() == 1 && usable[0].base == 0xAA);
        const std::vector<MultibootMemoryRegion> good{{0x1000, 0x1000, 1}};
        const std::vector<PhysicalMemoryReservation> bad_reservation{{std::numeric_limits<std::uint64_t>::max() - 1, 8}};
        assert(!build_usable_physical_ranges(good, bad_reservation, 0x10000, usable));
        assert(usable.size() == 1 && usable[0].base == 0xAA);
    }
    {
        const std::vector<MultibootMemoryRegion> firmware{{0x1000, 0, 1}};
        const std::vector<PhysicalMemoryReservation> none;
        std::vector<PhysicalMemoryRange> usable{{0xAA, 0xBB}};
        assert(build_usable_physical_ranges(firmware, none, 0x10000, usable));
        assert(usable.empty());
    }
    return 0;
}
