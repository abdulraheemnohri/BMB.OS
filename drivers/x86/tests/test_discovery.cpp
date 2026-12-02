#include "pci.hpp"
#include "acpi.hpp"
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <unordered_map>
using namespace bmb::drivers::x86;
int main(){
 std::uint32_t selected=0; std::unordered_map<std::uint32_t,std::uint32_t> regs;
 auto out=[&](std::uint16_t port,std::uint32_t value){assert(port==0xCF8);selected=value;};
 auto in32=[&](std::uint16_t port){assert(port==0xCFC);auto it=regs.find(selected);return it==regs.end()?0xFFFFFFFFu:it->second;};
 auto in8=[&](std::uint16_t){return std::uint8_t(0);};
 ConfigMechanism1 pci(in8,in32,out);
 PciAddress a{0,2,0}; const auto key=0x80000000u|(2u<<11);
 regs[key]=0x12348086u; regs[key+4]=0x00100007u; regs[key+8]=0x02000001u;
 regs[key+0x0C]=0;
 auto id=pci.read32(a,0); assert(id==0x12348086u);
 assert(pci.read16(a,0)==0x8086u); assert(pci.read16(a,2)==0x1234u);
 bool threw=false; try{(void)pci.read32({0,32,0},0);}catch(...){threw=true;} assert(threw);
 std::array<std::byte,36> table{}; table[0]=std::byte{'T'};table[1]=std::byte{'E'};table[2]=std::byte{'S'};table[3]=std::byte{'T'};
 table[4]=std::byte{36}; table[8]=std::byte{1};
 std::uint8_t sum=0; for(auto x:table)sum=std::uint8_t(sum+std::to_integer<std::uint8_t>(x)); table[9]=std::byte(std::uint8_t(0-sum));
 AcpiTable parsed; assert(parse_sdt_header(table,parsed)); assert(parsed.signature=="TEST"&&parsed.length==36);
 table[10]=std::byte{1}; assert(!parse_sdt_header(table,parsed));
 return 0;
}
