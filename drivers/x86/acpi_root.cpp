#include "acpi_root.hpp"
#include "acpi.hpp"
#include <algorithm>
namespace bmb::drivers::x86 {
namespace {
std::uint32_t read_u32_le(std::span<const std::byte> b,std::size_t p) noexcept {
 return std::uint32_t(std::to_integer<std::uint8_t>(b[p])) |
        (std::uint32_t(std::to_integer<std::uint8_t>(b[p+1]))<<8) |
        (std::uint32_t(std::to_integer<std::uint8_t>(b[p+2]))<<16) |
        (std::uint32_t(std::to_integer<std::uint8_t>(b[p+3]))<<24);
}
std::uint64_t read_u64_le(std::span<const std::byte> b,std::size_t p) noexcept {
 return std::uint64_t(read_u32_le(b,p)) |
        (std::uint64_t(read_u32_le(b,p+4))<<32);
}
}
bool parse_acpi_root_table(std::span<const std::byte> b,
                           std::vector<std::uint64_t>& out) noexcept {
 AcpiTable h;
 if(!parse_sdt_header(b,h)) return false;
 const bool xsdt=h.signature=="XSDT";
 if(!xsdt&&h.signature!="RSDT") return false;
 const std::size_t width=xsdt?8u:4u;
 const std::size_t payload=std::size_t(h.length)-36u;
 if(payload%width!=0) return false;
 std::vector<std::uint64_t> parsed;
 parsed.reserve(payload/width);
 for(std::size_t p=36;p<h.length;p+=width) {
  const std::uint64_t address=xsdt?read_u64_le(b,p):read_u32_le(b,p);
  if(address==0||std::find(parsed.begin(),parsed.end(),address)!=parsed.end()) return false;
  parsed.push_back(address);
 }
 out=std::move(parsed);
 return true;
}
}
