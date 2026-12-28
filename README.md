# VOID

VOID is a lightweight terminal-based messaging application written in C++ using UDP sockets and a custom application-layer protocol.

The project explores low-level networking, protocol design, and client-server architecture without external networking libraries.

## Features

- Client-server messaging over UDP
- Custom packet serialization and deserialization
- Client session management
- Heartbeat mechanism with PING/PONG and timeouts
- Connection and disconnection handling

## Build

Requires a C++ compiler, CMake, and a POSIX-compatible system.

```sh
cmake -S . -B build
cmake --build build
```

## Usage

Start the server with a port, then connect a client using its local port, the server IP, and the server port.

```sh
./build/server 9000
./build/client 8080 127.0.0.1 9000
```

## Status

Under active development. VOID is an experimental project, not a production-ready or encrypted messaging service.
