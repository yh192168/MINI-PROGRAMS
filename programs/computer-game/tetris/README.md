# Tetris

A keyboard-playable terminal Tetris game, a separately tested reference rules kernel, and a freestanding Linux x86-64 executable-size candidate.

## Current smallest verified profile

**2,576 bytes** — stripped, static Linux x86-64 ELF, built with `-Oz -flto`.

SHA-256: `ab99fb9b97df5b2f959aead825e9780ff8006dc0571f94f8cd84088523ae44de`

The build uses direct Linux `read`, `write`, `ioctl`, `nanosleep`, and `exit` syscalls. It has no C-library or dynamic-loader dependency. PTY integration tests exercise keyboard input, status rendering, exit, and terminal cursor restoration. The reference kernel suite separately tests movement, rotation, gravity, hard drop, top-out, clearing two lines, scoring, and invalid API inputs.

| Profile | Complete ELF bytes | SHA-256 |
|---|---:|---|
| `-Os -flto` | 2,640 | `0ca23b0e92538015adc0120eda6897de6a92c166a2249b498f4db72568a7cbf8` |
| `-Oz -flto` | **2,576** | `ab99fb9b97df5b2f959aead825e9780ff8006dc0571f94f8cd84088523ae44de` |
| `-Oz -flto -fno-inline-small-functions` | 2,576 | `f8b206c1437b53a373f0f5e3fb36619d5e41ee3c44b4316c7d0aaa928710747e` |

All three candidates passed the PTY test and had no undefined external symbols in GitHub Actions run [#51886484245](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51886484245). The 2,576-byte result is an engineering baseline, not a Guinness-certified record.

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
