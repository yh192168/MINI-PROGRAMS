# Tetris

A complete keyboard-playable POSIX terminal game, a separately tested rules kernel, and an initial freestanding Linux x86-64 implementation for size experiments.

## Build and run

```sh
make -C programs tetris-build
./programs/computer-game/tetris/reference/tetris
```

Controls: A/D move, W rotate, S soft drop, Space hard drop, Q quit. Requires a POSIX terminal and C11 compiler.

## Tiny candidate

`tiny/linux_x86_64.c` is a direct-syscall terminal frontend. It uses Linux x86-64 `read`, `write`, `ioctl`, `nanosleep`, and `exit`, links without libc or a dynamic loader, and reuses the separately tested rule kernel. It is measured as a complete static ELF; the PTY test is not included in the executable.

The piece sequence remains deterministic (fixed seven-piece cycle), which keeps runs reproducible. This is not yet a randomized-bag implementation. No minimum-size or Guinness record claim is made until the new candidate's size and behavior are measured in CI.

## Behavior

Seven tetrominoes, wall/floor/board collision, clockwise rotation with horizontal kicks, gravity, locking, line clearing, score, levels, hard/soft drop, and game over. The independent kernel tests cover invalid inputs, top-out, line clearing and score, rotation, and gravity.
