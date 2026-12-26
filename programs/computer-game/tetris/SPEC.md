# Tetris behavior contract

- Board: 10 columns by 20 visible rows; rows above the top are allowed during spawn.
- Pieces: I, O, T, S, Z, J, L; four fixed orientations each.
- Controls: left/right translation, clockwise rotation, one-row soft drop, hard drop, quit.
- Rotation: clockwise with horizontal kicks in order 0, -1, +1, -2, +2.
- Collision: walls, floor, and occupied cells reject a placement.
- Locking: a piece locks when it cannot descend; any completed rows are removed and rows above shift down.
- Scoring: 100/300/500/800 points for one/two/three/four rows, multiplied by current level.
- Level: starts at 1 and increases by one per ten cleared rows.
- End: game over when a newly spawned piece overlaps the locked board, or a locked piece occupies a cell above row zero.
- Runtime: POSIX TTY, termios, select, read/write; no graphics or external library dependency.
- Randomness: the reference currently uses a deterministic seven-piece cycle to make tests and behavior reproducible. This is a baseline, not a claim of standard randomized-bag behavior.
