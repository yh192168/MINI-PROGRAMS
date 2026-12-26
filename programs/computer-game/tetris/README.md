# Tetris

A keyboard-playable terminal Tetris game, a separately tested reference rules kernel, and a freestanding Linux x86-64 executable-size candidate.

## Current smallest verified profile

**2,072 bytes** — loadable, stripped, static Linux x86-64 ELF, built with `-Oz -flto -fno-inline-small-functions -mno-sse -mno-sse2 -mno-mmx -fno-ipa-cp -DTETRIS_TINY_PROFILE -DTETRIS_PACKED_BOARD`.

SHA-256: `7dfc7cccfe459df3175f4dfe1085994ea28b50677a68530d33bee831a67f61d8`

The build uses direct Linux `read`, `write`, `ioctl`, `nanosleep`, and `exit` syscalls. It has no C-library or dynamic-loader dependency. PTY integration tests exercise keyboard input, status rendering, exit, and terminal cursor restoration. The reference kernel suite separately tests movement, rotation, gravity, hard drop, top-out, clearing two lines, scoring, and invalid API inputs.

| Profile | Complete ELF bytes | SHA-256 |
|---|---:|---|
| `-Os -flto` | 2,424 | `93d2999079ae09b8060480646238bf1d746af28432f5cc4b3e4d9fecfc7461e3` |
| `-Oz -flto` | 2,360 | `2841d6ab7aff25f9882e25fbb2bf5875bf6d600c47fe799ae162dd9725321dc4` |
| `-Oz -flto -DTETRIS_TINY_PROFILE` | 2,264 | `c4865d29f7fa94419bd011816f077401e6778a3d91d06404ac3679e460d433ff` |
| Tiny profile + no SSE/SSE2/MMX | 2,232 | `d40e1ff83df79f72de5982d4b7137a4b3efb037dc268b187f89fa549755718a0` |
| **Packed board + tiny profile + no SSE/SSE2/MMX** | **2,168** | `87ca74469b08291d5686733dbefe9412b882edb57278a284e730ad59ae9f0779` |
| Packed board + no SSE/SSE2/MMX + no tree dominator optimizations | 2,104 | `673eeaf7c0d5e1580417e703a8637d535773a7d6781f9f9eacf399920eb534e8` |
| **Packed board + no SSE/SSE2/MMX + no IPA constant propagation** | **2,072** | `7dfc7cccfe459df3175f4dfe1085994ea28b50677a68530d33bee831a67f61d8` |

The expanded size matrix, including packed-row collision-check experiments, passed its kernel/PTY/no-undefined-symbol checks in [GitHub Actions run #51913979157](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51913979157). The selected 2,072-byte profile is 504 bytes smaller than the earlier 2,576-byte executable and 32 bytes smaller than the 2,104-byte no-dominator candidate. A separate packed-row fast-fit experiment passed its correctness comparison but produced 2,264 bytes, so it was not adopted. The selected default build, packed-board kernel tests, PTY tests, and no-undefined-symbol check all passed. This is an engineering candidate, not a Guinness-certified record.

## Build and run

Reference POSIX frontend:

```sh
make -C programs tetris-build
./programs/computer-game/tetris/reference/tetris
```

Build and test the freestanding size variants:

```sh
make -C programs tetris-test
make -C programs tetris-size
make -C programs tetris-tiny-build
./programs/build/tetris-linux-x86_64
```

Controls: A/D move, W rotate, S soft drop, Space hard drop, Q quit.

## Behavior contract and limitation

The program supports all seven tetromino shapes, wall/floor/board collision, clockwise rotation with horizontal kicks, gravity, locking, line clearing, score, levels, soft/hard drop, and game over. The current piece order is a fixed deterministic seven-piece cycle, not randomized seven-bag. The executable targets Linux x86-64 terminals only.
