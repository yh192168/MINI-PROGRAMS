# MINI-PROGRAMS series roadmap

## Phase 1 — independent baselines (in progress)
- Othello: readable rules reference, independent tiny bitboard move selector, and differential protocol tests.
- Chess: validated 0x88 legal-move reference with perft and special-rule fixtures; next, reduce move-generation and FEN/protocol overhead.
- Pong: deterministic game kernel and complete POSIX terminal frontend; next, reduce state representation, terminal control, and rendering cost.
- Preserve the original Shogi source, CI, logs, and optimization branches.
- Run the series CI and measured-size report on `main`.

## Phase 2 — algorithm and executable minimization
- Compare byte-board scanning, bitboards, and packed-board representations for Othello.
- Compare 0x88, mailbox, 0x bitboards, and generated attack tables for Chess.
- Compare byte-sized game state, direct terminal writes, and assembly for Pong.
- Compare C size builds, freestanding ELF, DOS COM x86, and Z80 flat binaries under explicitly matched behavior contracts.
- Report complete executables separately from rules kernels, protocols, and runtime-assisted demos.
- Keep disassembly, build scripts, emulator tests, and independent oracles with every candidate.

## Phase 3 — extend the series
- Tic-Tac-Toe and Nim as tiny algorithm baselines.
- Snake, Connect Four, 2048, Breakout, Tetris, and Minesweeper as additional games.
- Interpreters, parsers, codecs, emulators, and cellular automata as non-game entries.

## Current limitations
The reference programs and first candidates are engineering baselines, not minimum-size records. Othello's first tiny candidate only selects a legal move from a supplied position; it is not a full interactive game. Chess omits repetition and several draw adjudications. Pong's terminal frontend is POSIX-specific. No MINI-PROGRAMS size record is currently claimed.
