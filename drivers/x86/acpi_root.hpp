#pragma once
#include <cstdint>
#include <span>
#include <vector>
namespace bmb::drivers::x86 {
// Parses an already-mapped ACPI RSDT/XSDT. Returned values are physical
// addresses only; this function never dereferences or maps them.
bool parse_acpi_root_table(std::span<const std::byte> table,
                           std::vector<std::uint64_t>& physical_tables) noexcept;
}
