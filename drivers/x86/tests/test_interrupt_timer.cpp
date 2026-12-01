#include "madt.hpp"
#include "pic.hpp"
#include "pit.hpp"
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <vector>
using namespace bmb::drivers::x86;
static void put32(std::vector<std::byte>& b,std::size_t p,std::uint32_t v){for(int i=0;i<4;++i)b[p+i]=std::byte((v>>(i*8))&255);}
static void checksum(std::vector<std::byte>& b){b[9]=std::byte{0};std::uint8_t s=0;for(auto x:b)s=std::uint8_t(s+std::to_integer<std::uint8_t>(x));b[9]=std::byte(std::uint8_t(0-s));}
int main(){
 std::vector<std::byte> m(64);m[0]=std::byte{'A'};m[1]=std::byte{'P'};m[2]=std::byte{'I'};m[3]=std::byte{'C'};
 put32(m,4,64);m[8]=std::byte{1};put32(m,36,0xFEE00000);put32(m,40,1);
 m[44]=std::byte{0};m[45]=std::byte{8};m[46]=std::byte{2};m[47]=std::byte{7};put32(m,48,1);
 m[52]=std::byte{1};m[53]=std::byte{12};m[54]=std::byte{3};put32(m,56,0xFEC00000);put32(m,60,0);checksum(m);
 MadtInfo info;assert(parse_madt(m,info));assert(info.local_apics.size()==1&&info.local_apics[0].apic_id==7);assert(info.io_apics.size()==1&&info.io_apics[0].address==0xFEC00000);
 m[53]=std::byte{1};assert(!parse_madt(m,info));
 std::vector<std::pair<std::uint16_t,std::uint8_t>> writes;
 std::uint8_t master_mask=0xFF,slave_mask=0xFF;\n Pic8259 pic([&](std::uint16_t p){return p==0x21?master_mask:slave_mask;},[&](auto p,auto v){writes.emplace_back(p,v);if(p==0x21)master_mask=v;else if(p==0xA1)slave_mask=v;});
 assert(pic.remap(0x20,0x28));assert(writes.size()==10);assert((writes[2]==std::pair<std::uint16_t,std::uint8_t>(0x21,0x20)));\n pic.mask_irq(1,false);assert((master_mask&2)==0);pic.mask_irq(9,true);assert((slave_mask&2)!=0);
 writes.clear();Pit8254 pit([&](auto p,auto v){writes.emplace_back(p,v);});
 std::uint16_t d=0;assert(Pit8254::divisor_for_hz(100,d)&&d>11900&&d<12000);assert(!Pit8254::divisor_for_hz(0,d));assert(pit.configure_channel0(100));assert(writes.size()==3&&writes[0].first==0x43);
 return 0;
}
