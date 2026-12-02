#pragma once

#include <cstdint>

namespace bmb::x86 {

inline constexpr std::uint64_t kPagingPresent  = 1ULL << 0;
inline constexpr std::uint64_t kPagingWritable = 1ULL << 1;
inline constexpr std::uint64_t kPagingUser     = 1ULL << 2;
inline constexpr std::uint64_t kPagingPwt      = 1ULL << 3;
inline constexpr std::uint64_t kPagingPcd      = 1ULL << 4;
inline constexpr std::uint64_t kPagingAccessed = 1ULL << 5;
inline constexpr std::uint64_t kPagingDirty    = 1ULL << 6;
inline constexpr std::uint64_t kPagingGlobal   = 1ULL << 8;
inline constexpr std::uint64_t kPagingNoExecute= 1ULL << 63;
inline constexpr std::uint64_t kPagingLarge    = 1ULL << 7;

struct PageTableIndices {
    std::uint16_t pml4{};
    std::uint16_t pdpt{};
    std::uint16_t pd{};
    std::uint16_t pt{};
    std::uint16_t offset{};
};

bool is_canonical_virtual_address(std::uint64_t address,
                                 unsigned virtual_address_bits = 48) noexcept;
bool decode_page_table_indices(std::uint64_t virtual_address,
                               PageTableIndices& out,
                               unsigned virtual_address_bits = 48) noexcept;

// physical_address_bits is the CPU-reported MAXPHYADDR (12..52).
// NX flags are accepted only when execute_disable_supported is true.
// Output is unchanged on invalid input.
bool make_page_table_entry_4k(std::uint64_t physical_address,
                              std::uint64_t flags,
                              unsigned physical_address_bits,
                              bool execute_disable_supported,
                              std::uint64_t& out) noexcept;

bool make_page_directory_entry_2m(std::uint64_t physical_address,
                                  std::uint64_t flags,
                                  unsigned physical_address_bits,
                                  bool execute_disable_supported,
                                  std::uint64_t& out) noexcept;

bool make_cr3_value(std::uint64_t pml4_physical_address,
                    std::uint64_t& out) noexcept;

} // namespace bmb::x86
