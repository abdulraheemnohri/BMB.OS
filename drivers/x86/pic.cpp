#include "pic.hpp"
#include <stdexcept>
namespace bmb::drivers::x86 {
Pic8259::Pic8259(Out8 out):out_(out){if(!out_)throw std::invalid_argument("PIC port writer required");}
bool Pic8259::remap(std::uint8_t m,std::uint8_t s) const {
 if((m&7)||(s&7)||m<0x20||s<0x20||m==s||m+7>=s&&s+7>=m)return false;
 out_(0x20,0x11);out_(0xA0,0x11);
 out_(0x21,m);out_(0xA1,s);
 out_(0x21,0x04);out_(0xA1,0x02);
 out_(0x21,0x01);out_(0xA1,0x01);
 out_(0x21,0xFF);out_(0xA1,0xFF);
 return true;
}
void Pic8259::set_masks(std::uint8_t m,std::uint8_t s) const {out_(0x21,m);out_(0xA1,s);}
void Pic8259::mask_irq(std::uint8_t irq,bool masked) const {
 if(irq>15)throw std::out_of_range("IRQ must be 0..15");
 const auto port=irq<8?0x21:0xA1;const auto bit=std::uint8_t(1u<<(irq&7));
 // Read-modify-write must be performed by caller with a serialized port-I/O layer;
 // this helper only writes the requested one-bit mask to an already-read mask.
 (void)port;(void)bit;
 throw std::logic_error("use set_masks with a serialized read-modify-write implementation");
}
}
