# Pong — 1,728-byte Linux x86-64 package

**Executable:** `bin/pong-linux-x86_64`  
**Measured size:** 1,728 bytes  
**SHA-256:** `6f684797446ebbc05153245a49765897b84bad04ce5f28cbb5130211113d0d3a`  
**Target:** Linux x86-64 static freestanding ELF; POSIX-compatible Linux terminal.

## Contract

A complete terminal Pong game: 40×20 playing field, human paddle, deterministic CPU paddle, ball movement, wall and paddle collisions, scoring, and first-to-five win condition. The player uses W/S to move and Q to quit.

The executable directly calls Linux `ioctl`, `read`, `write`, `nanosleep`, and `exit` syscalls. It has no C-library or dynamic-loader dependency. It requires a Linux TTY; it is not a platform-independent ROM or bare-metal image.

## Files

- `bin/`: measured ELF executable.
- `src/reference/`: deterministic Pong game kernel.
- `src/tiny/`: minimal terminal frontend.
- `tests/`: game-kernel tests and PTY integration test.
- `docs/`: project overview and behavior contract.
- `manifest.json`: executable hash and interface.

## Rebuild and test

Requires a GCC-compatible compiler with LTO support and a POSIX PTY environment.

```sh
./build.sh
```
