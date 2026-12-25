# MINI-PROGRAMS series roadmap

## Phase 1 — independent baselines
- Othello: finish reference rule tests and deterministic opponent.
- Chess: finish reference legal-move tests, including castling, en passant, and promotion.
- Pong: finish deterministic game kernel and terminal frontend.
- Keep the original Shogi source, CI, logs, and binary experiments intact.

## Phase 2 — compare tiny targets
- Choose a common 16-bit flat-binary target (DOS COM / x86) and an 8-bit target (Z80) where the behavior contracts can be reproduced.
- Report rules kernel, playable interface, and computer opponent separately.
- Add disassembly, build scripts, emulators, and independent tests to each tiny candidate.

## Phase 3 — extend the series
- Tic-Tac-Toe and Nim as tiny algorithm baselines.
- Snake, Connect Four, 2048, and Breakout as additional games.
- Interpreter, parser, codec, emulator, and cellular automaton projects as non-game entries.

## Current limitations
The Othello and Chess sources are first reference implementations and require more edge-case and differential testing before public record claims. Chess currently omits repetition and draw adjudication. Pong has a deterministic game kernel and POSIX terminal frontend; the frontend is platform-dependent.
