# MINI-PROGRAMS series roadmap

## Phase 1 — independent baselines
- Othello: finish reference rules and deterministic opponent tests.
- Chess: validate legal moves with perft fixtures, including castling, en passant, and promotion.
- Pong: finish deterministic kernel and terminal frontend.
- Preserve the original Shogi source, CI, logs, and optimization branches.

## Phase 2 — compare tiny targets
- Compare flat-binary x86 DOS COM and Z80 builds under identical behavior contracts.
- Report rules kernels, playable interfaces, and computer opponents separately.
- Add disassembly, build scripts, emulators, and independent tests to each tiny candidate.

## Phase 3 — extend the series
- Tic-Tac-Toe and Nim as tiny algorithm baselines.
- Snake, Connect Four, 2048, and Breakout as additional games.
- Interpreters, parsers, codecs, emulators, and cellular automata as non-game entries.

## Current limitations
The current reference programs are first milestones and need additional differential and edge-case testing before any record claim. Chess omits repetition and several draw adjudications. Pong's terminal frontend is POSIX-specific. No MINI-PROGRAMS size record is currently claimed.
