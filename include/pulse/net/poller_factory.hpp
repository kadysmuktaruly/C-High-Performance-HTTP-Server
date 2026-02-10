#pragma once

#include <memory>
#include "pulse/net/poller.hpp"

namespace pulse::net {
std::unique_ptr<Poller> make_poller();
}
