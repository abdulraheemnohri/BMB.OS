#include "pci.hpp"
#include <cassert>
using namespace bmb::drivers::x86;
int main(){
 auto io=decode_pci_bar(0x0000C001u);assert(io&&io->io_space&&io->base==0xC000u&&!io->is_64bit);
 auto mem=decode_pci_bar(0xFEBF0008u);assert(mem&&!mem->io_space&&mem->prefetchable&&mem->base==0xFEBF0000u);
 assert(!decode_pci_bar(0x00000004u));
 assert(!decode_pci_bar(0x00000000u));
 assert(!decode_pci_bar(0x00000006u,0u));
 auto wide=decode_pci_bar(0x0000000Cu,0x00000012u);assert(wide&&wide->is_64bit&&wide->prefetchable&&wide->base==0x1200000000ull);
 assert(!decode_pci_bar(0x0000000Cu));
 assert(!decode_pci_bar(0xFFFFFFFFu));
}
