#include "pit.hpp"
#include <stdexcept>
namespace bmb::drivers::x86 {
namespace { constexpr std::uint32_t input_hz=1193182; }
Pit8254::Pit8254(Out8 out):out_(out){if(!out_)throw std::invalid_argument("PIT port writer required");}
bool Pit8254::divisor_for_hz(std::uint32_t hz,std::uint16_t& divisor) noexcept {
 if(hz==0||hz>input_hz)return false;
 const auto d=(input_hz+hz/2)/hz;
 if(d==0||d>65535)return false;
 divisor=static_cast<std::uint16_t>(d);return true;
}
bool Pit8254::configure_channel0(std::uint32_t hz) const {
 std::uint16_t d=0;if(!divisor_for_hz(hz,d))return false;
 out_(0x43,0x34);out_(0x40,static_cast<std::uint8_t>(d&0xFF));out_(0x40,static_cast<std::uint8_t>(d>>8));return true;
}
}
