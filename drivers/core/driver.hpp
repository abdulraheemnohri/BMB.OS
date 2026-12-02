#pragma once
#include <cstdint>
#include <string>
#include <vector>
namespace bmb::drivers {
enum class Bus : std::uint8_t { pci=1, usb=2, virtio=3, platform=4 };
enum class State : std::uint8_t { discovered, matched, initialized, failed, removed };
struct DeviceId { Bus bus; std::uint16_t vendor; std::uint16_t device; std::uint8_t class_code=0; std::uint8_t subclass=0; };
struct Device { DeviceId id; std::string name; State state=State::discovered; };
struct Match { Bus bus; std::uint16_t vendor; std::uint16_t device; int priority=0; };
class Driver {
public:
 virtual ~Driver()=default;
 virtual const char* name() const noexcept=0;
 virtual const std::vector<Match>& matches() const noexcept=0;
 // Must validate resources before touching hardware. This host core never supplies MMIO/DMA handles.
 virtual bool initialize(Device& device)=0;
 virtual void shutdown(Device& device) noexcept=0;
};
}
