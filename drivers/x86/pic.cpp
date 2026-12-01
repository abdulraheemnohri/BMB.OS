#include "pic.hpp"
#include <stdexcept>
namespace bmb::drivers::x86 {
Pic8259::Pic8259(In8 in,Out8 out):in_(in),out_(out){if(!in_||!out_)throw std::invalid_argument("PIC port I/O callbacks required");}
bool Pic8259::remap(std::uint8_t m,std::uint8_t s) const {
 const bool aligned=((m&7)==0)&&((s&7)==0);
 const bool valid=m>=0x20&&s>=0x20&&m!=s;
 const bool overlap=(unsigned(m)+7>=s)&&(unsigned(s)+7>=m);
 if(!aligned||!valid||overlap)return false;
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
 const std::uint16_t port=irq<8?0x21:0xA1;
 const auto bit=static_cast<std::uint8_t>(1u<<(irq&7));
 auto value=in_(port);
 value=masked?static_cast<std::uint8_t>(value|bit):static_cast<std::uint8_t>(value&~bit);
 out_(port,value);
}
}
