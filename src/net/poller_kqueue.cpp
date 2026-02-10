#include "pulse/net/poller_kqueue.hpp"

#include <sys/event.h>
#include <unistd.h>

#include <stdexcept>

namespace pulse::net {

KqueuePoller::KqueuePoller() {
  kq_ = ::kqueue();
  if (kq_ == -1) throw std::runtime_error("kqueue failed");
}

KqueuePoller::~KqueuePoller() {
  if (kq_ != -1) ::close(kq_);
}

void KqueuePoller::add_read(int fd) {
  struct kevent ev;
  EV_SET(&ev, fd, EVFILT_READ, EV_ADD | EV_ENABLE, 0, 0, nullptr);
  if (::kevent(kq_, &ev, 1, nullptr, 0, nullptr) < 0)
    throw std::runtime_error("kevent add_read failed");
}

void KqueuePoller::add_write(int fd) {
  struct kevent ev;
  EV_SET(&ev, fd, EVFILT_WRITE, EV_ADD | EV_ENABLE, 0, 0, nullptr);
  if (::kevent(kq_, &ev, 1, nullptr, 0, nullptr) < 0)
    throw std::runtime_error("kevent add_write failed");
}

void KqueuePoller::del(int fd) {
  struct kevent ev[2];
  EV_SET(&ev[0], fd, EVFILT_READ, EV_DELETE, 0, 0, nullptr);
  EV_SET(&ev[1], fd, EVFILT_WRITE, EV_DELETE, 0, 0, nullptr);
  ::kevent(kq_, ev, 2, nullptr, 0, nullptr);
}

std::vector<Event> KqueuePoller::wait(int timeout_ms) {
  struct timespec ts;
  struct timespec* pts = nullptr;

  if (timeout_ms >= 0) {
    ts.tv_sec = timeout_ms / 1000;
    ts.tv_nsec = (timeout_ms % 1000) * 1'000'000;
    pts = &ts;
  }

  std::vector<struct kevent> kev(256);
  int n = ::kevent(kq_, nullptr, 0, kev.data(), (int)kev.size(), pts);
  if (n < 0) throw std::runtime_error("kevent wait failed");

  std::vector<Event> out;
  out.reserve((size_t)n);

  for (int i = 0; i < n; ++i) {
    std::uint32_t mask = 0;
    if (kev[i].filter == EVFILT_READ) mask |= kReadable;
    if (kev[i].filter == EVFILT_WRITE) mask |= kWritable;
    out.push_back(Event{(int)kev[i].ident, mask});
  }
  return out;
}

}  // namespace pulse::net
