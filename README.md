Most C++ “backend” projects online are just REST wrappers around libraries.

This project is different:
it builds the core server infrastructure from first principles.

The goal is to understand and demonstrate:

event-driven server design

kernel I/O polling (kqueue/epoll model)

socket lifecycle

separation of networking layers

scalable backend architecture

This mirrors how systems like Nginx, Redis, and many trading systems operate.


ARCHITECTURE:

Client (curl/browser)
        ↓
TCP Socket
        ↓
Acceptor (listening socket)
        ↓
Poller (kqueue)
        ↓
EventLoop
        ↓
Connection handling
        ↓
HTTP response


