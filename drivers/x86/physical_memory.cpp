#include "physical_memory.hpp"

#include <algorithm>
#include <limits>

namespace bmb::x86 {
namespace {
struct Interval { std::uint64_t begin{}; std::uint64_t end{}; };

bool make_interval(std::uint64_t base, std::uint64_t length, Interval& out) {
    if (length > std::numeric_limits<std::uint64_t>::max() - base) return false;
    out = {base, base + length};
    return true;
}

void sort_and_merge(std::vector<Interval>& ranges) {
    std::sort(ranges.begin(), ranges.end(), [](const Interval& a, const Interval& b) {
        return a.begin < b.begin || (a.begin == b.begin && a.end < b.end);
    });
    std::size_t write = 0;
    for (const auto& current : ranges) {
        if (write == 0 || current.begin > ranges[write - 1].end) {
            ranges[write++] = current;
        } else if (current.end > ranges[write - 1].end) {
            ranges[write - 1].end = current.end;
        }
    }
    ranges.resize(write);
}
} // namespace

bool build_usable_physical_ranges(
    std::span<const MultibootMemoryRegion> firmware_regions,
    std::span<const PhysicalMemoryReservation> reservations,
    std::uint64_t physical_limit,
    std::vector<PhysicalMemoryRange>& out) {
    std::vector<Interval> usable;
    std::vector<Interval> reserved;
    usable.reserve(firmware_regions.size());
    reserved.reserve(reservations.size());

    for (const auto& region : firmware_regions) {
        Interval interval{};
        if (!make_interval(region.base, region.length, interval)) return false;
        if (region.type != 1 || region.length == 0 || region.base >= physical_limit) continue;
        interval.end = std::min(interval.end, physical_limit);
        if (interval.begin < interval.end) usable.push_back(interval);
    }
    for (const auto& reservation : reservations) {
        Interval interval{};
        if (!make_interval(reservation.base, reservation.length, interval)) return false;
        if (reservation.length == 0 || reservation.base >= physical_limit) continue;
        interval.end = std::min(interval.end, physical_limit);
        if (interval.begin < interval.end) reserved.push_back(interval);
    }

    sort_and_merge(usable);
    sort_and_merge(reserved);
    std::vector<PhysicalMemoryRange> result;
    for (const auto& ram : usable) {
        std::uint64_t cursor = ram.begin;
        for (const auto& block : reserved) {
            if (block.end <= cursor) continue;
            if (block.begin >= ram.end) break;
            if (block.begin > cursor) result.push_back({cursor, block.begin - cursor});
            if (block.end > cursor) cursor = std::min(block.end, ram.end);
            if (cursor == ram.end) break;
        }
        if (cursor < ram.end) result.push_back({cursor, ram.end - cursor});
    }
    out.swap(result);
    return true;
}
} // namespace bmb::x86
