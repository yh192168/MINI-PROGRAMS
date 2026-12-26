# Tiny one-request HTTP server protocol

## Scope

- The server binds only to IPv4 loopback (127.0.0.1).
- It binds an ephemeral TCP port, listens for one client, handles one request, then closes and exits.
- The ephemeral port is written to stdout as exactly two bytes in network byte order before accept().
- It does not listen on public interfaces and is not a general-purpose or concurrent web server.

## Request policy

- The server reads the request header through \`\r\n\r\n\`, with a 128-byte maximum.
- A completed header whose first four bytes are exactly \`GET \` receives HTTP/1.0 200 with a fixed text body \`Hello, world!\`.
- Any other method prefix, short request, incomplete header, or header over 128 bytes receives HTTP/1.0 400 with an empty body.
- The method prefix is the only request validation. The path, HTTP version, individual headers, and body are not parsed.
- The server accepts a single client connection and then exits.

## Response

The success response includes Content-Length: 13, Content-Type: text/plain, and Connection: close. The bad-request response includes Content-Length: 0 and Connection: close.

The tiny ELF uses Linux x86-64 socket, bind, listen, getsockname, accept, read, write, close, and exit syscalls. It is statically linked without a C library. The loopback Python client validates the ephemeral port handoff and the 200/400 response behavior.
