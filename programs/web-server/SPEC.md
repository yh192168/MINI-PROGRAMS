# Tiny HTTP Server v0.1

- Bind address: 127.0.0.1 only.
- TCP port: 8080.
- Handles one request and exits.
- `GET / HTTP/1.x` returns a fixed text response; other request lines return 404.
- No filesystem access, dynamic routing, uploads, authentication, or remote-interface binding.
- The test connects only to loopback.
