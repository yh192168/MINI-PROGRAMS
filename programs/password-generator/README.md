# Alphanumeric Password Generator

Initial implementation: generate 1–255 uniformly selected alphanumeric characters.

The tiny Linux x86-64 version reads one length byte and obtains random bytes from the kernel `getrandom` syscall. It uses rejection sampling to avoid modulo bias over the 62-character alphabet, then writes exactly the requested number of characters. It does not use time, process IDs, or an ordinary PRNG as the randomness source.

The reference implementation uses an injectable random-byte source for deterministic tests. The tiny protocol is documented in [SPEC.md](SPEC.md).

```sh
make -C programs password-build
make -C programs password-test
```

The first executable size and SHA-256 will be recorded after compiler-matrix and integrated CI verification. This is a compact generator, not a password manager or a Guinness-certified record.
