#include "acpi_root.hpp"
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <vector>
using namespace bmb::drivers::x86;
static void put32(std::vector<std::byte>& b,std::size_t p,std::uint32_t v){for(unsigned i=0;i<4;++i)b[p+i]=std::byte((v>>(8*i))&255);}
static void put64(std::vector<std::byte>& b,std::size_t p,std::uint64_t v){for(unsigned i=0;i<8;++i)b[p+i]=std::byte((v>>(8*i))&255);}
static void seal(std::vector<std::byte>& b){b[9]=std::byte{0};std::uint8_t s=0;for(auto x:b)s=std::uint8_t(s+std::to_integer<std::uint8_t>(x));b[9]=std::byte(std::uint8_t(0-s));}
int main(){
 std::vector<std::byte> rsdt(40);rsdt[0]=std::byte{'R'};rsdt[1]=std::byte{'S'};rsdt[2]=std::byte{'D'};rsdt[3]=std::byte{'T'};put32(rsdt,4,40);put32(rsdt,36,0x12345000);seal(rsdt);
 std::vector<std::uint64_t> addresses{99};assert(parse_acpi_root_table(rsdt,addresses));assert(addresses.size()==1&&addresses[0]==0x12345000);
 std::vector<std::byte> xsdt(44);xsdt[0]=std::byte{'X'};xsdt[1]=std::byte{'S'};xsdt[2]=std::byte{'D'};xsdt[3]=std::byte{'T'};put32(xsdt,4,44);put64(xsdt,36,0x123456789ABC0000ull);seal(xsdt);
 assert(parse_acpi_root_table(xsdt,addresses));assert(addresses.size()==1&&addresses[0]==0x123456789ABC0000ull);
 xsdt[4]=std::byte{43};seal(xsdt);assert(!parse_acpi_root_table(xsdt,addresses));
 std::vector<std::byte> duplicate(52);duplicate[0]=std::byte{'X'};duplicate[1]=std::byte{'S'};duplicate[2]=std::byte{'D'};duplicate[3]=std::byte{'T'};put32(duplicate,4,52);put64(duplicate,36,0x1000);put64(duplicate,44,0x1000);seal(duplicate);assert(!parse_acpi_root_table(duplicate,addresses));
 return 0;
}
