#include "page_frame_allocator.hpp"

#include <cassert>
#include <cstdint>
#include <limits>
#include <vector>

using namespace bmb::x86;

int main() {
    PageFrameAllocator allocator;
    const std::vector<PhysicalMemoryRange> ranges{
        {0x1000, 0x9000}, {0x20000, 0x4000}
    };
    assert(allocator.initialize(ranges));
    assert(allocator.free_pages() == 13);

    PageFrameAllocation first{};
    assert(allocator.allocate(2, 4, first));
    assert(first.physical_base == 0x4000);
    assert(first.page_count == 2);
    assert(allocator.free_pages() == 11);

    PageFrameAllocation second{};
    assert(allocator.allocate(3, 1, second));
    assert(second.physical_base == 0x1000);
    assert(allocator.free_pages() == 8);
    assert(allocator.outstanding_allocations() == 2);

    assert(!allocator.release({second.physical_base, 2})); // partial free rejected
    assert(allocator.release(second));
    assert(!allocator.release(second)); // double free rejected
    assert(allocator.release(first));
    assert(allocator.free_pages() == 13);
    assert(allocator.outstanding_allocations() == 0);

    PageFrameAllocation all{};
    assert(allocator.allocate(9, 1, all));
    assert(all.physical_base == 0x1000);
    assert(!allocator.allocate(5, 1, first));
    assert(allocator.release(all));

    const auto before = allocator.free_pages();
    const std::vector<PhysicalMemoryRange> unaligned{{0x1001, 0x1000}};
    assert(!allocator.initialize(unaligned));
    assert(allocator.free_pages() == before); // failed re-init is transactional
    assert(!allocator.allocate(0, 1, first));
    assert(!allocator.allocate(1, 3, first)); // alignment must be power of two

    const std::vector<PhysicalMemoryRange> overflow{{
        std::numeric_limits<std::uint64_t>::max() - 0xFFF, 0x2000
    }};
    assert(!allocator.initialize(overflow));
    assert(allocator.free_pages() == before);
    return 0;
}
