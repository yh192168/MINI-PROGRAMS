# Pong — minimum computer-game project

Status: deterministic reference kernel plus a complete **1,200-byte freestanding Linux x86-64 terminal game**.

The game preserves its complete interaction contract: a 40×20 playfield, player and CPU paddles, ball movement, wall and paddle collisions, scoring, CPU movement, a first-to-five win condition, keyboard input, and terminal rendering.

The tiny terminal frontend uses direct Linux x86-64 syscalls for terminal mode changes (`ioctl`), input (`read`), output (`write`), timing (`nanosleep`), and exit. It does not link the C library or use a dynamic loader. The PTY smoke test checks keyboard input, exit, score rendering, and cursor restoration.

## Verified candidate sizes

| Candidate | Bytes | Compiler flags |
|---|---:|---|
| `-Os -flto` | 1,728 | `-fno-jump-tables` |
| `-Oz -flto` | 1,640 | `-fno-jump-tables` |
| `-Oz -flto -fno-inline-small-functions` | 1,632 | `-fno-jump-tables` |
| Single-write + compact score | 1,520 | `-DPONG_SINGLE_WRITE -DPONG_COMPACT_SCORE` |
| Packed state + single-write | 1,448 | `-DPONG_TINY_STATE -DPONG_SINGLE_WRITE -DPONG_COMPACT_SCORE` |
| **No SSE/SSE2/MMX + packed state, after ELF metadata removal** | **1,200** | `-mno-sse -mno-sse2 -mno-mmx` plus compact-state flags |

Selected candidate SHA-256:

`f098734730f28bfe3d10a87ad1a1e2e2a0362cd87681102cb5e110b9c4d77b58`

All eleven compiler/state variants passed the PTY test and had no undefined external symbols in [GitHub Actions run #51911004905](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51911004905). The selected 1,200-byte build is 216 bytes (13.24%) smaller than the previous 1,632-byte candidate. This is an engineering baseline, not a Guinness-certified record.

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
