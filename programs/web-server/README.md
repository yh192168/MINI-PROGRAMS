# Tiny One-Request HTTP Server

Initial implementation: a loopback-only HTTP/1.0 server that accepts one TCP connection and handles one request.

It binds to 127.0.0.1 on an OS-assigned port, writes that port to stdout as a two-byte network-order value, then accepts a single request. It reads through the header terminator \`\r\n\r\n\` up to 128 bytes. A completed header beginning with \`GET \` receives a fixed 200 response; other methods, short requests, incomplete headers, and oversized headers receive 400.

The server checks only the four-byte method prefix. It does not parse paths, versions, individual headers, or request bodies. It is not suitable as a general-purpose, concurrent, or public-facing server.

\`\`\`sh
make -C programs web-server-build
make -C programs web-server-test
\`\`\`

The first executable byte count and SHA-256 will be recorded after compiler-matrix and integrated CI verification. This is an engineering candidate, not a Guinness-certified record.
