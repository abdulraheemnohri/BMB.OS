#pragma once
#include <cstddef>
#include <cstdint>
#include <span>
#include <string>
#include <vector>
namespace bmb::drivers::x86 {
struct AcpiTable { std::string signature; std::uint32_t length{}; std::uint8_t revision{}; };
bool checksum_ok(std::span<const std::byte> bytes) noexcept;
bool valid_rsdp(std::span<const std::byte> bytes) noexcept;
bool parse_sdt_header(std::span<const std::byte> bytes, AcpiTable& out) noexcept;
}
