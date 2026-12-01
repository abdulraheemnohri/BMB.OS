#pragma once
#include "driver.hpp"
#include <memory>
#include <vector>
namespace bmb::drivers {
class Registry {
 std::vector<std::shared_ptr<Driver>> drivers_;
public:
 bool add(std::shared_ptr<Driver> driver);
 Driver* find(const DeviceId& id) const noexcept;
 bool bind(Device& device) const;
 void unbind(Device& device) const noexcept;
 std::size_t size() const noexcept { return drivers_.size(); }
};
}
