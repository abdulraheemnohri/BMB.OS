#include "paging.hpp"

namespace bmb::x86 {
namespace {
constexpr std::uint64_t kAddressLowMask4k = (1ULL << 12) - 1;
constexpr std::uint64_t kAddressLowMask2m = (1ULL << 21) - 1;
constexpr std::uint64_t kAllowedLeafFlags =
    kPagingPresent | kPagingWritable | kPagingUser | kPagingPwt |
    kPagingPcd | kPagingAccessed | kPagingDirty | kPagingGlobal |
    kPagingNoExecute;
bool valid_phys_bits(unsigned bits) { return bits >= 12 && bits <= 52; }
std::uint64_t physical_mask(unsigned bits) {
    return ((1ULL << bits) - 1) & ~kAddressLowMask4k;
}
bool flags_valid(std::uint64_t flags, bool nx_supported) {
    if ((flags & ~kAllowedLeafFlags) != 0) return false;
    return nx_supported || (flags & kPagingNoExecute) == 0;
}
} // namespace

bool is_canonical_virtual_address(std::uint64_t address,
                                 unsigned bits) noexcept {
    if (bits != 48 && bits != 57) return false;
    const auto sign = (address >> (bits - 1)) & 1ULL;
    const auto upper = address >> bits;
    const auto expected = sign ? ((1ULL << (64 - bits)) - 1) : 0ULL;
    return upper == expected;
}

bool decode_page_table_indices(std::uint64_t address, PageTableIndices& out,
                               unsigned bits) noexcept {
    if (!is_canonical_virtual_address(address, bits)) return false;
    PageTableIndices value{};
    value.pml4 = static_cast<std::uint16_t>((address >> 39) & 0x1FF);
    value.pdpt = static_cast<std::uint16_t>((address >> 30) & 0x1FF);
    value.pd   = static_cast<std::uint16_t>((address >> 21) & 0x1FF);
    value.pt   = static_cast<std::uint16_t>((address >> 12) & 0x1FF);
    value.offset = static_cast<std::uint16_t>(address & 0xFFF);
    out = value;
    return true;
}

bool make_page_table_entry_4k(std::uint64_t physical, std::uint64_t flags,
                              unsigned bits, bool nx_supported,
                              std::uint64_t& out) noexcept {
    if (!valid_phys_bits(bits) || !flags_valid(flags, nx_supported) ||
        (physical & kAddressLowMask4k) != 0 ||
        (physical & ~physical_mask(bits)) != 0) return false;
    out = physical | flags;
    return true;
}

bool make_page_directory_entry_2m(std::uint64_t physical, std::uint64_t flags,
                                  unsigned bits, bool nx_supported,
                                  std::uint64_t& out) noexcept {
    if (!valid_phys_bits(bits) || !flags_valid(flags, nx_supported) ||
        (physical & kAddressLowMask2m) != 0 ||
        (physical & ~physical_mask(bits)) != 0) return false;
    out = physical | flags | kPagingLarge;
    return true;
}

bool make_cr3_value(std::uint64_t physical, std::uint64_t& out) noexcept {
    if ((physical & kAddressLowMask4k) != 0 ||
        (physical >> 52) != 0) return false;
    out = physical;
    return true;
}

} // namespace bmb::x86
