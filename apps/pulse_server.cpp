#include <sys/socket.h>
#include <unistd.h>
#include <cstring>
#include <cerrno>
#include <iostream>

#include "pulse/net/acceptor.hpp"
#include "pulse/net/event_loop.hpp"
#include "pulse/net/poller_factory.hpp"

static const char* kResp =
  "HTTP/1.1 200 OK\r\n"
  "Content-Length: 12\r\n"
  "Connection: close\r\n"
  "\r\n"
  "hello world\n";

int main() {
  pulse::net::Acceptor acc(8080);
  auto poller = pulse::net::make_poller();

  poller->add_read(acc.fd());
  pulse::net::EventLoop loop(std::move(poller));

  std::cout << "Listening on 8080\n";

  while (true) {
    auto events = loop.poll(-1);

    for (auto& ev : events) {
      int fd = ev.fd;

      if (fd == acc.fd()) {
        while (true) {
          int client = acc.accept_one();
          if (client < 0) {
            if (errno == EAGAIN || errno == EWOULDBLOCK) break;
            break;
          }
          loop.add_client(client);
        }
        continue;
      }

      char buf[4096];
      ssize_t r = ::recv(fd, buf, sizeof(buf), 0);
      if (r <= 0) {
        ::close(fd);
        loop.del_fd(fd);
        continue;
      }

      ::send(fd, kResp, std::strlen(kResp), 0);
      ::close(fd);
      loop.del_fd(fd);
    }
  }
}
