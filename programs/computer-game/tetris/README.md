# Tetris

A complete, keyboard-playable terminal Tetris implementation and a separate rule kernel intended for executable-size experiments.

## Build and run

```sh
make -C programs tetris-build
./programs/computer-game/tetris/reference/tetris
```

Controls: A/D move, W rotate, S soft drop, Space hard drop, Q quit. Requires a POSIX terminal and C11 compiler.

## Current scope

Seven tetrominoes, collision detection, rotation with horizontal wall kicks, gravity, locking, completed-line clearing, score, level progression, and game over. The readable reference implementation is deliberately kept separate from future tiny binary candidates.

## Size work

No minimum-size claim is made yet. First establish a complete, independently tested behavior baseline; then compare compact C, freestanding Linux, and DOS/8086 profiles under explicit input/output contracts.
