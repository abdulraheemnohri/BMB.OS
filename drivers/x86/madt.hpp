#pragma once
#include <cstdint>
#include <span>
#include <vector>
namespace bmb::drivers::x86 {
struct MadtLocalApic { std::uint8_t processor_uid{}, apic_id{}, flags{}; };
struct MadtIoApic { std::uint8_t id{}; std::uint32_t address{}, gsi_base{}; };
struct MadtInfo {
 std::uint32_t local_apic_address{}, flags{};
 std::vector<MadtLocalApic> local_apics;
 std::vector<MadtIoApic> io_apics;
};
bool parse_madt(std::span<const std::byte> table, MadtInfo& out) noexcept;
}
