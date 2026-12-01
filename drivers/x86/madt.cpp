#include "madt.hpp"
#include "acpi.hpp"
#include <cstring>\n#include <utility>
namespace bmb::drivers::x86 {
namespace {
template<class T> bool read_at(std::span<const std::byte> b,std::size_t off,T& v) noexcept {
 if(off>b.size()||sizeof(T)>b.size()-off)return false;
 std::memcpy(&v,b.data()+off,sizeof(T));return true;
}
}
bool parse_madt(std::span<const std::byte> b,MadtInfo& out) noexcept {
 AcpiTable h;
 if(!parse_sdt_header(b,h)||h.signature!="APIC"||h.length<44)return false;
 MadtInfo parsed;
 if(!read_at(b,36,parsed.local_apic_address)||!read_at(b,40,parsed.flags))return false;
 std::size_t p=44;
 while(p<h.length) {
  if(h.length-p<2)return false;
  const auto type=std::to_integer<std::uint8_t>(b[p]);
  const auto len=std::to_integer<std::uint8_t>(b[p+1]);
  if(len<2||len>h.length-p)return false;
  if(type==0) {
   if(len<8)return false;
   MadtLocalApic e{};
   e.processor_uid=std::to_integer<std::uint8_t>(b[p+2]);
   e.apic_id=std::to_integer<std::uint8_t>(b[p+3]);
   if(!read_at(b,p+4,e.flags))return false;
   if(e.flags&3)parsed.local_apics.push_back(e);
  } else if(type==1) {
   if(len<12)return false;
   MadtIoApic e{};
   e.id=std::to_integer<std::uint8_t>(b[p+2]);
   if(!read_at(b,p+4,e.address)||!read_at(b,p+8,e.gsi_base))return false;
   parsed.io_apics.push_back(e);
  } else if(type==5) {
   if(len<12)return false;
   std::uint64_t address=0;
   if(!read_at(b,p+4,address)||address>0xFFFFFFFFu)return false;
   parsed.local_apic_address=static_cast<std::uint32_t>(address);
  }
  p+=len;
 }
 out=std::move(parsed);return true;
}
}
