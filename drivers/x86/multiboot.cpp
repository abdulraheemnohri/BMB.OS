#include "multiboot.hpp"

#include <limits>

namespace bmb::x86 {
namespace {

std::uint32_t read_u32_le(const std::uint8_t* p) {
    return static_cast<std::uint32_t>(p[0]) |
           (static_cast<std::uint32_t>(p[1]) << 8) |
           (static_cast<std::uint32_t>(p[2]) << 16) |
           (static_cast<std::uint32_t>(p[3]) << 24);
}

std::uint64_t read_u64_le(const std::uint8_t* p) {
    return static_cast<std::uint64_t>(read_u32_le(p)) |
           (static_cast<std::uint64_t>(read_u32_le(p + 4)) << 32);
}

} // namespace

bool parse_multiboot1_memory_map(
    std::span<const std::uint8_t> payload,
    std::vector<MultibootMemoryRegion>& out) {
    constexpr std::size_t minimum_record_payload = 20;
    std::vector<MultibootMemoryRegion> parsed;
    std::size_t offset = 0;

    while (offset < payload.size()) {
        if (payload.size() - offset < sizeof(std::uint32_t)) {
            return false;
        }

        const std::uint32_t record_size = read_u32_le(payload.data() + offset);
        if (record_size < minimum_record_payload) {
            return false;
        }

        const std::size_t remaining_after_size =
            payload.size() - offset - sizeof(std::uint32_t);
        if (record_size > remaining_after_size) {
            return false;
        }

        const std::uint8_t* record = payload.data() + offset + sizeof(std::uint32_t);
        const std::uint64_t base = read_u64_le(record);
        const std::uint64_t length = read_u64_le(record + 8);
        const std::uint32_t type = read_u32_le(record + 16);

        if (length > std::numeric_limits<std::uint64_t>::max() - base) {
            return false;
        }

        parsed.push_back({base, length, type});
        offset += sizeof(std::uint32_t) + static_cast<std::size_t>(record_size);
    }

    if (parsed.empty()) {
        return false;
    }

    out.swap(parsed);
    return true;
}

} // namespace bmb::x86
