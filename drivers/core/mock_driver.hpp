#pragma once
#include "driver.hpp"
namespace bmb::drivers {
class MockDriver final : public Driver {
 std::vector<Match> ids_; bool succeed_;
public:
 explicit MockDriver(std::vector<Match> ids,bool succeed=true):ids_(std::move(ids)),succeed_(succeed){}
 const char* name() const noexcept override { return "test-mock"; }
 const std::vector<Match>& matches() const noexcept override { return ids_; }
 bool initialize(Device&) override { return succeed_; }
 void shutdown(Device&) noexcept override {}
};
}
