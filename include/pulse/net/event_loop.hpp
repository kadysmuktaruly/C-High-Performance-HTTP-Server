#pragma once
#include <memory>
#include <vector>
#include "pulse/net/poller.hpp"

namespace pulse::net {

class EventLoop {
public:
  explicit EventLoop(std::unique_ptr<Poller> poller);

  std::vector<Event> poll(int timeout_ms);
  void add_client(int fd);
  void del_fd(int fd);

private:
  std::unique_ptr<Poller> poller_;
};

}  // namespace pulse::net
