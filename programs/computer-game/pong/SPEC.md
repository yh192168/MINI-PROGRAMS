# Pong behavior contract v1

- Single human player versus deterministic computer paddle.
- Fixed logical playfield: 40 columns × 20 rows.
- Two vertical paddles, each five cells high.
- One ball, integer coordinates, one-cell step per tick.
- Top/bottom wall bounce; paddle contact reverses horizontal velocity.
- A missed ball awards a point to the other side and serves again.
- First player to five points wins.
- Human input per tick: -1 up, 0 hold, +1 down.
- Computer controller moves toward the ball, at most one cell per tick.
- Game kernel is deterministic and independent of terminal rendering.

The initial terminal frontend targets POSIX terminals. Platform services and terminal output are counted separately from the kernel.
