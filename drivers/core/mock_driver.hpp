#pragma once
#include "driver.hpp"
#include <string>
#include <utility>
namespace bmb::drivers {
class MockDriver final : public Driver {
 std::vector<Match> ids_;
 bool succeed_;
 std::string name_;
public:
 explicit MockDriver(std::vector<Match> ids,bool succeed=true,std::string name="test-mock")
  :ids_(std::move(ids)),succeed_(succeed),name_(std::move(name)){}
 const char* name() const noexcept override { return name_.c_str(); }
 const std::vector<Match>& matches() const noexcept override { return ids_; }
 bool initialize(Device&) override { return succeed_; }
 void shutdown(Device&) noexcept override {}
};
}
