#pragma once
#include "pulse/net/poller.hpp"

namespace pulse::net {

class KqueuePoller final : public Poller {
public:
  KqueuePoller();
  ~KqueuePoller() override;

  void add_read(int fd) override;
  void add_write(int fd) override;
  void del(int fd) override;
  std::vector<Event> wait(int timeout_ms) override;

private:
  int kq_{-1};
};

}
