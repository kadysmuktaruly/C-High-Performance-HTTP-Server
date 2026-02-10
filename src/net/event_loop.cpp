#include "pulse/net/event_loop.hpp"

namespace pulse::net {

EventLoop::EventLoop(std::unique_ptr<Poller> poller)
    : poller_(std::move(poller)) {}

std::vector<Event> EventLoop::poll(int timeout_ms) {
  return poller_->wait(timeout_ms);
}

void EventLoop::add_client(int fd) {
  poller_->add_read(fd);
}

void EventLoop::del_fd(int fd) {
  poller_->del(fd);
}

}  // namespace pulse::net
