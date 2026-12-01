#include "registry.hpp"
#include <algorithm>
namespace bmb::drivers {
bool Registry::add(std::shared_ptr<Driver> d){ if(!d||!d->name()||!*d->name()||d->matches().empty()) return false; if(std::any_of(drivers_.begin(),drivers_.end(),[&](const auto&x){return x->name()==std::string(d->name());})) return false; drivers_.push_back(std::move(d)); return true; }
Driver* Registry::find(const DeviceId& id) const noexcept { Driver* best=nullptr; int score=-2147483647; for(const auto&d:drivers_) for(const auto&m:d->matches()) if(m.bus==id.bus&&m.vendor==id.vendor&&m.device==id.device&&m.priority>score){best=d.get();score=m.priority;} return best; }
bool Registry::bind(Device& device) const { if(device.state!=State::discovered) return false; auto*d=find(device.id); if(!d) return false; device.state=State::matched; try { if(!d->initialize(device)){device.state=State::failed;return false;} device.state=State::initialized;return true;} catch(...) {device.state=State::failed;return false;} }
void Registry::unbind(Device& device) const noexcept { if(device.state!=State::initialized)return; if(auto*d=find(device.id))d->shutdown(device); device.state=State::removed; }
}
