#pragma once

#include "physical_memory.hpp"

#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace bmb::x86 {

inline constexpr std::uint64_t kPageFrameSize = 4096;

struct PageFrameAllocation {
    std::uint64_t physical_base{};
    std::uint64_t page_count{};
};

// Host-testable metadata allocator. It returns physical frame numbers only;
// it does not map memory, touch page contents, or provide synchronization.
// The caller must serialize access and establish usable ranges/reservations.
class PageFrameAllocator {
public:
    bool initialize(std::span<const PhysicalMemoryRange> usable_ranges);
    bool allocate(std::uint64_t page_count, std::uint64_t alignment_pages,
                  PageFrameAllocation& out);
    bool release(const PageFrameAllocation& allocation);

    std::uint64_t free_pages() const noexcept;
    std::size_t outstanding_allocations() const noexcept;

private:
    struct FrameRange { std::uint64_t begin{}; std::uint64_t end{}; };
    std::vector<FrameRange> free_;
    std::vector<PageFrameAllocation> allocated_;
    std::uint64_t free_pages_{};
    bool initialized_{};
};

} // namespace bmb::x86
