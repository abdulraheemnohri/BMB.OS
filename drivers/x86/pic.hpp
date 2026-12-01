#pragma once
#include <cstdint>
#include <functional>
namespace bmb::drivers::x86 {
class Pic8259 {
public:
 using In8=std::function<std::uint8_t(std::uint16_t)>;
 using Out8=std::function<void(std::uint16_t,std::uint8_t)>;
 Pic8259(In8 in,Out8 out);
 bool remap(std::uint8_t master_offset,std::uint8_t slave_offset) const;
 void set_masks(std::uint8_t master,std::uint8_t slave) const;
 void mask_irq(std::uint8_t irq,bool masked) const;
private: In8 in_; Out8 out_;
};
}
