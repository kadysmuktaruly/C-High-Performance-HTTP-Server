#include "pulse/net/acceptor.hpp"

#include <arpa/inet.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cstring>
#include <stdexcept>

namespace pulse::net {

static void set_reuseaddr(int fd) {
  int yes = 1;
  if (::setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes)) < 0)
    throw std::runtime_error("setsockopt SO_REUSEADDR failed");
}

static void set_nonblocking(int fd) {
  int flags = ::fcntl(fd, F_GETFL, 0);
  if (flags < 0) throw std::runtime_error("fcntl F_GETFL failed");
  if (::fcntl(fd, F_SETFL, flags | O_NONBLOCK) < 0)
    throw std::runtime_error("fcntl F_SETFL O_NONBLOCK failed");
}

Acceptor::Acceptor(int port) {
  listen_fd_ = ::socket(AF_INET, SOCK_STREAM, 0);
  if (listen_fd_ < 0) throw std::runtime_error("socket failed");

  set_reuseaddr(listen_fd_);
  set_nonblocking(listen_fd_);

  sockaddr_in addr;
  std::memset(&addr, 0, sizeof(addr));
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = htonl(INADDR_ANY);
  addr.sin_port = htons(static_cast<uint16_t>(port));

  if (::bind(listen_fd_, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0)
    throw std::runtime_error("bind failed");

  if (::listen(listen_fd_, 128) < 0)
    throw std::runtime_error("listen failed");
}

Acceptor::~Acceptor() {
  if (listen_fd_ != -1) ::close(listen_fd_);
}

int Acceptor::fd() const { return listen_fd_; }

int Acceptor::accept_one() {
  int client = ::accept(listen_fd_, nullptr, nullptr);
  if (client >= 0) set_nonblocking(client);
  return client;
}

}  // namespace pulse::net
