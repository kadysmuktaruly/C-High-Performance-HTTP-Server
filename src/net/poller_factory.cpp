#include "pulse/net/poller_factory.hpp"
#include "pulse/net/poller_kqueue.hpp"

namespace pulse::net {

std::unique_ptr<Poller> make_poller() {
  return std::make_unique<KqueuePoller>();
}

}  // namespace pulse::net
