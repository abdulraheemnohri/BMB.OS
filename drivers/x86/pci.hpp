#pragma once
#include <cstdint>
#include <functional>
#include <optional>
#include <vector>
namespace bmb::drivers::x86 {
struct PciAddress { std::uint8_t bus{}, device{}, function{}; };
struct PciIdentity {
 PciAddress address{};
 std::uint16_t vendor{}, device_id{}, command{}, status{};
 std::uint8_t revision{}, prog_if{}, subclass{}, class_code{}, header_type{};
};
struct PciBar {
 bool io_space{};
 bool is_64bit{};
 bool prefetchable{};
 std::uint64_t base{};
};
// Decodes an already-read BAR value. For a 64-bit memory BAR, high_dword is required.
// This never probes BAR size and never writes PCI configuration space.
std::optional<PciBar> decode_pci_bar(std::uint32_t low,
                                    std::optional<std::uint32_t> high_dword = std::nullopt) noexcept;
class ConfigMechanism1 {
public:
 using In8=std::function<std::uint8_t(std::uint16_t)>;
 using In32=std::function<std::uint32_t(std::uint16_t)>;
 using Out32=std::function<void(std::uint16_t,std::uint32_t)>;
 ConfigMechanism1(In8 in8, In32 in32, Out32 out32);
 std::uint32_t read32(PciAddress a, std::uint8_t offset) const;
 std::uint16_t read16(PciAddress a, std::uint8_t offset) const;
 std::uint8_t read8(PciAddress a, std::uint8_t offset) const;
 std::vector<PciIdentity> enumerate(std::uint8_t first_bus=0, std::uint8_t last_bus=255) const;
private: In8 in8_; In32 in32_; Out32 out32_;
};
}
