#include "acpi.hpp"
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <vector>
using namespace bmb::drivers::x86;
int main(){
 std::vector<std::byte> region(96);
 const char sig[8]={'R','S','D',' ','P','T','R',' '};
 for(int i=0;i<8;++i)region[32+i]=std::byte(sig[i]);
 region[32+15]=std::byte{0};region[32+8]=std::byte{0};
 std::uint8_t sum=0;for(int i=32;i<52;++i)sum=std::uint8_t(sum+std::to_integer<std::uint8_t>(region[i]));
 region[32+8]=std::byte(std::uint8_t(0-sum));
 auto found=find_rsdp_in_region(region,0xE0000);assert(found&&*found==0xE0020);
 region[32+8]^=std::byte{1};assert(!find_rsdp_in_region(region,0xE0000));
 assert(!find_rsdp_in_region(region,0xE0001));
}
