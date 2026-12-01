#pragma once
#include <cstdint>
#include <functional>
namespace bmb::drivers::x86 {
class Pit8254 {
public:
 using Out8=std::function<void(std::uint16_t,std::uint8_t)>;
 explicit Pit8254(Out8 out);
 static bool divisor_for_hz(std::uint32_t hz,std::uint16_t& divisor) noexcept;
 bool configure_channel0(std::uint32_t hz) const;
private: Out8 out_;
};
}
