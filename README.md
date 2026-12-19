# stream

---

## BRIEF

signal handling using the `sigaction` struct provided by the linux kernel. - library: signal.h

sockets API using the library `sys/socket.h`

Non-blocking I/O with linux `epoll` interface.

Separate helpers for input handling defined under `src/helper.c`.

Event driven architecture.

Linux syscalls directly instead of high level wrappers like fprintf() unless abstraction is required.

---

## ACK

Special Thanks to, [Brian "Beej" Hall](https://beej.us)

His networking guide (both C and Python) are worth your time.

Read the guides yourself, \[ [Beej's Guide To Network Programming](https://beej.us/guide/bgnet/html/split/), [Beej's Guide to Network Concepts](https://beej.us/guide/bgnet0/html/split/) \]
