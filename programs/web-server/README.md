# Tiny One-Request HTTP Server

Initial implementation: a loopback-only HTTP/1.0 server that accepts one TCP connection and handles one request.

It binds to 127.0.0.1 on an OS-assigned port, writes that port to stdout as a two-byte network-order value, then accepts a single request. A `GET ` prefix receives a fixed 200 response; any other or shorter prefix receives 400. It closes the connection and exits.

The request parser intentionally validates only the four-byte method prefix. It does not parse paths, versions, headers, or bodies. It is not suitable as a general-purpose, concurrent, or public-facing server.

```sh
make -C programs web-server-build
make -C programs web-server-test
```

The first executable byte count and SHA-256 will be recorded after compiler-matrix and integrated CI verification. This is an engineering candidate, not a Guinness-certified record.
