# Tetris — initial behavior contract

Version: 0.1

## Game rules

- A 10 × 20 visible well.
- Seven tetromino types: I, O, T, S, Z, J, L.
- One active falling piece at a time.
- Left/right movement, clockwise rotation, one-row soft drop, hard drop, and quit.
- Pieces stop at the floor or occupied cells and become part of the fixed board.
- Every complete horizontal row is removed; rows above it move downward.
- Score: 100 / 300 / 500 / 800 points for clearing 1 / 2 / 3 / 4 rows at once.
- A new piece that overlaps the fixed board ends the game.
- Piece selection uses a deterministic PRNG seed in tests. The first version does not claim a 7-bag randomizer.
- Rotation has no wall-kick system in version 0.1. A rotation that collides is rejected.

## Interface contract

The reference frontend runs on a POSIX terminal. Arrow keys move/rotate/drop, Space hard-drops, and Q quits. Terminal settings are restored on normal exit.

## Measurement policy

The game-state reference and frontend are tested independently. Candidate size is the complete executable file. The platform, CPU, loader, terminal interface, randomizer, and any omitted competitive features must be reported alongside the byte count.

## Out of scope for v0.1

Hold piece, ghost piece, next-piece preview, 7-bag randomizer, wall kicks, lock delay, T-spin scoring, multiplayer, and tournament guideline certification.
