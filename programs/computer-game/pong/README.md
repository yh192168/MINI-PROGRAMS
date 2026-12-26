# Pong — minimum computer-game project

Status: deterministic reference kernel plus a complete **1,632-byte freestanding Linux x86-64 terminal game**.

The game preserves its complete interaction contract: a 40×20 playfield, player and CPU paddles, ball movement, wall and paddle collisions, scoring, CPU movement, a first-to-five win condition, keyboard input, and terminal rendering.

The tiny terminal frontend uses direct Linux x86-64 syscalls for terminal mode changes (`ioctl`), input (`read`), output (`write`), timing (`nanosleep`), and exit. It does not link the C library or use a dynamic loader. The PTY smoke test checks keyboard input, exit, score rendering, and cursor restoration.

## Verified candidate sizes

| Candidate | Bytes | Compiler flags |
|---|---:|---|
| `-Os -flto` | 1,728 | `-fno-jump-tables` |
| `-Oz -flto` | 1,640 | `-fno-jump-tables` |
| `-Oz -flto -fno-inline-small-functions` | **1,632** | `-fno-jump-tables` |

Selected candidate SHA-256:

`cfe717bf358fd211d222d181ce0d6a70cfa2548a63757067fd255df2587d2973`

All three executable variants passed the PTY test and had no undefined external symbols in [GitHub Actions run #51886828076](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51886828076). The new selected build is 96 bytes (5.56%) smaller than the prior 1,728-byte candidate. This is an engineering baseline, not a Guinness-certified record.

## Build and test

```sh
make -C programs pong-build
./programs/computer-game/pong/reference/pong

make -C programs pong-tiny-build
./programs/build/pong-linux-x86_64

make -C programs pong-size
make -C programs pong-tiny-test
```

The executable is a Linux x86-64 TTY game, not a platform-independent ROM or bare-metal image. The readable POSIX frontend and deterministic kernel remain as comparison implementations.
