#pragma once
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <vector>
namespace bmb::drivers::x86 {
struct AcpiTable { std::string signature; std::uint32_t length{}; std::uint8_t revision{}; };
bool checksum_ok(std::span<const std::byte> bytes) noexcept;
bool valid_rsdp(std::span<const std::byte> bytes) noexcept;
// Scans an already-mapped region at 16-byte physical alignment; returns physical address only.
std::optional<std::uint64_t> find_rsdp_in_region(std::span<const std::byte> region,
                                                std::uint64_t physical_base) noexcept;
bool parse_sdt_header(std::span<const std::byte> bytes, AcpiTable& out) noexcept;
}
