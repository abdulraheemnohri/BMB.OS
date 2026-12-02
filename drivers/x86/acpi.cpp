#include "acpi.hpp"
#include <algorithm>
#include <cstring>
#include <limits>
namespace bmb::drivers::x86 {
bool checksum_ok(std::span<const std::byte> b) noexcept {
 std::uint8_t sum=0; for(auto x:b) sum=std::uint8_t(sum+std::to_integer<std::uint8_t>(x)); return sum==0;
}
bool valid_rsdp(std::span<const std::byte> b) noexcept {
 static constexpr char sig[]="RSD PTR ";
 if(b.size()<20||std::memcmp(b.data(),sig,8)!=0||!checksum_ok(b.first(20))) return false;
 const auto rev=std::to_integer<std::uint8_t>(b[15]);
 if(rev>=2) {
  if(b.size()<36) return false;
  std::uint32_t len=0; std::memcpy(&len,b.data()+20,4);
  if(len<36||len>b.size()) return false;
  return checksum_ok(b.first(len));
 }
 return true;
}
std::optional<std::uint64_t> find_rsdp_in_region(std::span<const std::byte> region,std::uint64_t base) noexcept {
 const std::size_t first=static_cast<std::size_t>((16u-(base&15u))&15u);
 for(std::size_t offset=first;offset<=region.size()&&region.size()-offset>=20;) {
  if(base>std::numeric_limits<std::uint64_t>::max()-offset) return std::nullopt;
  if(valid_rsdp(region.subspan(offset))) return base+offset;
  if(offset>std::numeric_limits<std::size_t>::max()-16) break;
  offset+=16;
 }
 return std::nullopt;
}
bool parse_sdt_header(std::span<const std::byte> b,AcpiTable& out) noexcept {
 if(b.size()<36) return false;
 std::uint32_t len=0; std::memcpy(&len,b.data()+4,4);
 if(len<36||len>b.size()||!checksum_ok(b.first(len))) return false;
 out.signature.assign(reinterpret_cast<const char*>(b.data()),4);
 out.length=len; out.revision=std::to_integer<std::uint8_t>(b[8]); return true;
}
}
