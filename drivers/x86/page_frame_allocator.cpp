#include "page_frame_allocator.hpp"

#include <algorithm>
#include <limits>

namespace bmb::x86 {
namespace {
bool add_overflows(std::uint64_t a, std::uint64_t b) {
    return b > std::numeric_limits<std::uint64_t>::max() - a;
}
bool align_up(std::uint64_t value, std::uint64_t alignment, std::uint64_t& out) {
    const auto remainder = value % alignment;
    const auto delta = remainder == 0 ? 0 : alignment - remainder;
    if (add_overflows(value, delta)) return false;
    out = value + delta;
    return true;
}
} // namespace

bool PageFrameAllocator::initialize(std::span<const PhysicalMemoryRange> ranges) {
    std::vector<FrameRange> normalized;
    for (const auto& range : ranges) {
        if (range.length == 0) continue;
        if (add_overflows(range.base, range.length)) return false;
        const auto end = range.base + range.length;
        if (range.base % kPageFrameSize != 0 || end % kPageFrameSize != 0) return false;
        normalized.push_back({range.base / kPageFrameSize, end / kPageFrameSize});
    }
    std::sort(normalized.begin(), normalized.end(), [](const auto& a, const auto& b) {
        return a.begin < b.begin;
    });
    std::uint64_t total = 0;
    for (std::size_t i = 0; i < normalized.size(); ++i) {
        if (normalized[i].begin >= normalized[i].end) return false;
        if (i != 0 && normalized[i].begin < normalized[i - 1].end) return false;
        const auto count = normalized[i].end - normalized[i].begin;
        if (add_overflows(total, count)) return false;
        total += count;
    }
    free_.swap(normalized);
    allocated_.clear();
    free_pages_ = total;
    initialized_ = true;
    return true;
}

bool PageFrameAllocator::allocate(std::uint64_t count, std::uint64_t alignment_pages,
                                  PageFrameAllocation& out) {
    if (!initialized_ || count == 0 || alignment_pages == 0 ||
        (alignment_pages & (alignment_pages - 1)) != 0 || count > free_pages_) return false;

    for (std::size_t i = 0; i < free_.size(); ++i) {
        std::uint64_t start{};
        if (!align_up(free_[i].begin, alignment_pages, start) ||
            count > free_[i].end - start || start > free_[i].end) continue;
        const auto end = start + count;
        const auto original = free_[i];
        std::vector<FrameRange> replacement;
        if (original.begin < start) replacement.push_back({original.begin, start});
        if (end < original.end) replacement.push_back({end, original.end});
        PageFrameAllocation allocation{start * kPageFrameSize, count};
        allocated_.push_back(allocation);
        free_.erase(free_.begin() + static_cast<std::ptrdiff_t>(i));
        free_.insert(free_.begin() + static_cast<std::ptrdiff_t>(i),
                     replacement.begin(), replacement.end());
        free_pages_ -= count;
        out = allocation;
        return true;
    }
    return false;
}

bool PageFrameAllocator::release(const PageFrameAllocation& allocation) {
    if (!initialized_ || allocation.page_count == 0 ||
        allocation.physical_base % kPageFrameSize != 0) return false;
    const auto it = std::find_if(allocated_.begin(), allocated_.end(), [&](const auto& item) {
        return item.physical_base == allocation.physical_base &&
               item.page_count == allocation.page_count;
    });
    if (it == allocated_.end()) return false;
    const auto begin = allocation.physical_base / kPageFrameSize;
    if (add_overflows(begin, allocation.page_count) ||
        add_overflows(free_pages_, allocation.page_count)) return false;
    free_.push_back({begin, begin + allocation.page_count});
    std::sort(free_.begin(), free_.end(), [](const auto& a, const auto& b) {
        return a.begin < b.begin;
    });
    std::vector<FrameRange> merged;
    for (const auto& range : free_) {
        if (!merged.empty() && merged.back().end == range.begin) merged.back().end = range.end;
        else merged.push_back(range);
    }
    free_.swap(merged);
    allocated_.erase(it);
    free_pages_ += allocation.page_count;
    return true;
}

std::uint64_t PageFrameAllocator::free_pages() const noexcept { return free_pages_; }
std::size_t PageFrameAllocator::outstanding_allocations() const noexcept { return allocated_.size(); }

} // namespace bmb::x86
