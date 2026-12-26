# Tetris — smallest falling-block game

Status: **reference engine started**. This first milestone is a playable Linux terminal implementation with an independently tested game-state core. Executable minimization follows only after the rules and input/output behavior are stable.

## First implementation

- Field: 10 columns × 20 visible rows.
- Pieces: all seven standard tetromino types.
- Actions: left/right, clockwise rotation, soft drop, hard drop, quit.
- Rules: collision detection, locking, line removal, scoring, spawn collision / game over.
- Runtime: portable C11 reference core; POSIX terminal frontend.
- Tests: deterministic C tests for movement, rotation, line clearing, locking, and game over.

Build and test:

```sh
make -C programs/tetris test
make -C programs/tetris
./programs/tetris/tetris
```

The reference implementation is intentionally readable. The next size pass will compare C `-Oz`, hand-written x86-64, and a DOS COM profile under separately specified interfaces. The complete executable file—not source length or only the game kernel—will be the reported measurement.

No record is claimed. Any record comparison must disclose rotation policy, wall kicks, randomizer, scoring, terminal/BIOS dependencies, and whether a human-playable interface is included.
