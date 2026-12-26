# Pong — minimum computer-game project

Status: deterministic reference kernel plus a complete **1,124-byte freestanding Linux x86-64 terminal game**.

The game preserves its 40×20 playfield, player and CPU paddles, ball movement, wall and paddle collisions, scoring, CPU movement, first-to-five win condition, keyboard input, and terminal rendering.

The tiny frontend uses direct Linux x86-64 syscalls for terminal mode changes, input, output, timing, and exit. It has no C-library or dynamic-loader dependency. The row-wise renderer updates each terminal row separately. The compact CLI profile removes API guards unreachable from the fixed executable entry point; the ordinary reference API and its rule tests remain available.

## Verified size progression

The sizes below are complete, loadable ELF sizes after removal of the unused ELF section-header table.

| Optimization stage | Bytes |
|---|---:|
| Initial `-Os -flto` | 1,516 |
| `-Oz -flto` | 1,429 |
| `-Oz` plus no small-function inlining | 1,417 |
| Single-write output + compact score | 1,309 |
| Packed game state | 1,232 |
| Compact CLI core + syscall macros | 1,185 |
| **Row-wise frame rendering** | **1,124** |

Selected candidate SHA-256:

`a456bbcb60743fbf9e3dce0f571927f68e3d292ae4dcdec417db1db016999daa`

The 1,124-byte row-wise renderer was built as the default tiny target and passed the reference kernel tests, PTY keyboard/output/quit/cursor-restoration tests, and the no-undefined-symbol check in [GitHub Actions run #51913979011](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51913979011). The broader row-renderer compiler matrix also passed in [run #51913570438](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51913570438). The result is 508 bytes (31.1%) smaller than the initial 1,632-byte candidate. This is an engineering measurement, not a Guinness-certified record.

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
