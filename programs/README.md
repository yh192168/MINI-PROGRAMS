# Program catalogue

MINI-PROGRAMS collects independent experiments to build extremely small executable programs. Each game or utility has its own behavior contract, reference implementation, tiny implementation, tests, and measured binary-size report.

## Active projects

| ID | Program | Category | Status |
|---|---|---|---|
| othello | Othello / Reversi | Board game | 1,000 B freestanding Linux selector; 737-position differential pass |
| chess | Chess | Board game | Size-oriented executable baseline |
| pong | Pong | Computer game | Full POSIX terminal game; size baseline |
| shogi | Japanese Shogi | Board game | Existing project preserved |

Planned entries: Tic-Tac-Toe, Connect Four, Nim, Gomoku, 2048, Snake, Tetris, Breakout, Minesweeper, Conway's Game of Life, and tiny non-game utilities.

The machine-readable registry is registry.json. The first reproducible sizes and their runtime assumptions are recorded in [bench/BASELINES.md](bench/BASELINES.md).

## Standard layout

Each project should converge on:

    programs/<id>/
      README.md
      SPEC.md
      reference/
      tiny/
      tests/
      bench/

A project may add platform-specific folders, assembly sources, emulators, and formal proofs. The project README must identify its reference implementation and current smallest verified binary.

## Fair comparison

All measured candidates must use a documented behavior contract and report the executable format, target CPU/OS, input/output, loader/runtime assumptions, supported features, toolchain, and exact byte count. A complete game, a rules-only kernel, and a computer opponent are distinct profiles.

Start a new project from TEMPLATE.md. For candidate ideas and priority, see ideas.md.
