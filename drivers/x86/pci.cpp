#include "pci.hpp"
#include <stdexcept>
namespace bmb::drivers::x86 {
std::optional<PciBar> decode_pci_bar(std::uint32_t low,std::optional<std::uint32_t> high) noexcept {
 if(low==0||low==0xFFFFFFFFu) return std::nullopt;
 PciBar bar{};
 if(low&1u) {
  bar.io_space=true;
  bar.base=std::uint64_t(low&~std::uint32_t(3));
  return bar;
 }
 const auto type=(low>>1)&3u;
 bar.prefetchable=(low&8u)!=0;
 if(type==3u) return std::nullopt;
 if(type==2u) {
  if(!high) return std::nullopt;
  bar.is_64bit=true;
  bar.base=(std::uint64_t(*high)<<32)|std::uint64_t(low&0xFFFFFFF0u);
  return bar;
 }
 if(high) return std::nullopt;
 bar.base=std::uint64_t(low&0xFFFFFFF0u);
 return bar;
}
ConfigMechanism1::ConfigMechanism1(In8 a, In32 b, Out32 c):in8_(a),in32_(b),out32_(c) {
 if(!in8_||!in32_||!out32_) throw std::invalid_argument("PCI I/O callbacks are required");
}
std::uint32_t ConfigMechanism1::read32(PciAddress a,std::uint8_t off) const {
 if(a.device>31||a.function>7||(off&3)||off>252) throw std::out_of_range("invalid PCI config address");
 const std::uint32_t address=0x80000000u|(std::uint32_t(a.bus)<<16)|(std::uint32_t(a.device)<<11)|(std::uint32_t(a.function)<<8)|off;
 out32_(0xCF8,address); return in32_(0xCFC);
}
std::uint16_t ConfigMechanism1::read16(PciAddress a,std::uint8_t off) const {
 if(off>254) throw std::out_of_range("invalid PCI config offset");
 auto v=read32(a,off&0xFC); return std::uint16_t(v>>((off&2)*8));
}
std::uint8_t ConfigMechanism1::read8(PciAddress a,std::uint8_t off) const {
 auto v=read32(a,off&0xFC); return std::uint8_t(v>>((off&3)*8));
}
std::vector<PciIdentity> ConfigMechanism1::enumerate(std::uint8_t first,std::uint8_t last) const {
 if(first>last) throw std::invalid_argument("first bus exceeds last bus");
 std::vector<PciIdentity> found;
 for(unsigned bus=first;bus<=last;++bus) for(unsigned dev=0;dev<32;++dev) {
  PciAddress a{std::uint8_t(bus),std::uint8_t(dev),0};
  if(read16(a,0)==0xFFFF) continue;
  const auto header=read8(a,0x0E);
  const unsigned functions=(header&0x80)?8:1;
  for(unsigned fn=0;fn<functions;++fn) {
   a.function=std::uint8_t(fn); const auto vendor=read16(a,0);
   if(vendor==0xFFFF) continue;
   const auto classreg=read32(a,0x08), ids=read32(a,0x00), cmd=read32(a,0x04);
   found.push_back({a,std::uint16_t(ids),std::uint16_t(ids>>16),std::uint16_t(cmd),std::uint16_t(cmd>>16),
    std::uint8_t(classreg),std::uint8_t(classreg>>8),std::uint8_t(classreg>>16),std::uint8_t(classreg>>24),read8(a,0x0E)});
  }
 }
 return found;
}
}
