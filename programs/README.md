# Program catalogue

Each entry is an independent, Guinness-oriented engineering project. The final objective is to define a precise record scope and seek official recognition; no title or record is currently certified.

| ID | Program | Category | Work directory | Current status |
|---|---|---|---|---|
| shogi | Japanese Shogi | Board game | [shogi](shogi/README.md) | 145 B DOS COM pseudo-legal generator; 100 B target; full C engine and rule tests |
| othello | Othello / Reversi | Board game | [othello](othello/README.md) | 54 B DOS COM v24 move selector; 115 B PASS/END profile; full reference game engine |
| chess | Chess | Board game | [chess](chess/README.md) | 3,904 B stripped freestanding Linux x86-64 ELF; perft and 8-valid/7-invalid FEN differential tests |
| pong | Pong | Computer game | [computer-game/pong](computer-game/pong/README.md) | 1,632 B complete freestanding Linux terminal candidate; PTY-tested |
| tetris | Tetris | Computer game | [computer-game/tetris](computer-game/tetris/README.md) | 2,576 B freestanding Linux x86-64 terminal candidate; PTY-tested |
| calculator | Calculator | Utility | [calculator](calculator/README.md) | 848 B freestanding Linux x86-64 candidate; 13 protocol tests |

The archived v1.0.0 package release predates the Tetris addition and later Chess/Calculator size reductions. Its contents remain documented as a historical package set; newer candidates must be rebuilt and published as a new version rather than silently changing the old release.

## Development targets

- Use the smallest practical language, executable format, loader, system interface, and runtime dependency set for each function contract.
- Keep complete readable reference implementations separate from deliberately narrowed size-record profiles.
- Preserve independent tests and differential oracles; an optimization is accepted only when correctness and the complete output size are measured.
- Record every candidate's toolchain, flags, byte count, SHA-256, input/output contract, preconditions, and excluded behavior.

From the repository root, `make programs-build` builds all active game and calculator targets, `make programs-test` runs the integrated test suite, and `make programs-size` records shared size baselines; `make -C programs tetris-size` compares the Tetris `-Os` and `-Oz` profiles. Individual game tests and size experiments remain available in their own project folders.
