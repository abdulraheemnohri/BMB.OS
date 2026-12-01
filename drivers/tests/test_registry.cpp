#include "../core/registry.hpp"
#include "../core/mock_driver.hpp"
#include <cassert>
using namespace bmb::drivers;
int main(){
 Registry r;
 auto d=std::make_shared<MockDriver>(std::vector<Match>{{Bus::pci,0x1af4,0x1001,10}});
 assert(r.add(d));assert(!r.add(d));
 Device dev{{Bus::pci,0x1af4,0x1001},"virtio-block"};
 assert(r.find(dev.id)==d.get());assert(r.bind(dev));assert(dev.state==State::initialized);
 r.unbind(dev);assert(dev.state==State::removed);
 Device unknown{{Bus::pci,0xffff,0xffff},"unknown"};
 assert(!r.bind(unknown));assert(unknown.state==State::discovered);
 auto bad=std::make_shared<MockDriver>(std::vector<Match>{{Bus::usb,1,2,1}},false,"test-failing-driver");
 assert(r.add(bad));
 Device fail{{Bus::usb,1,2},"test"};assert(!r.bind(fail));assert(fail.state==State::failed);
}
