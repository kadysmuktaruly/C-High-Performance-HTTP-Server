#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

namespace pulse::net {

struct Event {
  int fd;
  std::uint32_t mask;
};

class Poller {
public:
  virtual ~Poller() = default;

  virtual void add_read(int fd) = 0;
  virtual void add_write(int fd) = 0;
  virtual void del(int fd) = 0;

  virtual std::vector<Event> wait(int timeout_ms) = 0;
};

constexpr std::uint32_t kReadable = 1u << 0;
constexpr std::uint32_t kWritable = 1u << 1;

}  // namespace pulse::net
