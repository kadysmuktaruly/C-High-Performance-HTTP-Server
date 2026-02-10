#pragma once

namespace pulse::net {

class Acceptor {
public:
  Acceptor(int port);
  ~Acceptor();

  int fd() const;
  int accept_one();

private:
  int listen_fd_{-1};
};

}  // namespace pulse::net
