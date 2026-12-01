#pragma once
#include <cstdint>
#include <functional>
namespace bmb::drivers::x86 {
class Pic8259 {
public:
 using Out8=std::function<void(std::uint16_t,std::uint8_t)>;
 explicit Pic8259(Out8 out);
 bool remap(std::uint8_t master_offset,std::uint8_t slave_offset) const;
 void set_masks(std::uint8_t master,std::uint8_t slave) const;
 void mask_irq(std::uint8_t irq,bool masked) const;
private: Out8 out_;
};
}
