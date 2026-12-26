# Tiny One-Request HTTP Server

**Verified candidate: 898 bytes** — stripped static freestanding Linux x86-64 ELF.

SHA-256: \`b2d3954f67368b72ccebf6b8898d0d2cd36aafcfa6ab79e2bc36367398618b7b\`

The selected profile uses GCC \`-Oz -flto -fno-inline-small-functions\`. The complete ELF has one \`PT_LOAD\` segment, no section-header table, no C library, no dynamic loader, and no undefined external symbols.

## Behavior contract

- Binds only to IPv4 loopback (127.0.0.1) on an OS-assigned ephemeral port.
- Writes the chosen port to stdout as two bytes in network byte order.
- Accepts exactly one TCP connection and handles exactly one request.
- Reads the HTTP header through \`\r\n\r\n\` with a maximum of 128 bytes.
- A completed header beginning with \`GET \` returns HTTP/1.0 200 with body \`Hello, world!\`.
- POST, any other method prefix, a short request, incomplete headers, and oversized headers return HTTP/1.0 400 with an empty body.
- It validates only the first four request bytes. It does not parse the path, version, individual headers, or body.
- Closes the connection and exits after the response.

The server is not concurrent, is not public-facing, and is not a general-purpose web server.

## Compiler comparison

All five compiler profiles passed the loopback TCP integration test, one-\`PT_LOAD\` check, and no-undefined-symbol check:

| Compiler profile | Bytes |
|---|---:|
| \`-Os -flto\` | 898 |
| \`-Oz -flto\` | **898** |
| \`-Oz -flto -fno-inline-small-functions\` | **898** |
| \`-Oz -flto -fno-jump-tables\` | **898** |
| \`-Oz -flto -fno-inline-small-functions -fno-jump-tables\` | **898** |

## Verification and build

- Reference tests cover GET, POST, short prefixes, NULL, and empty input.
- The Python integration test creates a real loopback TCP connection and validates 200, 400, and incomplete-request responses.
- All five candidates have one load segment and no undefined external symbols.
- The compiler matrix passed in [GitHub Actions run #51900498304](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51900498304); the integrated repository build/size workflow passed in [run #51900498272](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51900498272).

\`\`\`sh
make -C programs web-server-build
make -C programs web-server-test
make -C programs size
\`\`\`

This is a constrained one-shot loopback HTTP server, not a general-purpose server or a Guinness-certified record.
