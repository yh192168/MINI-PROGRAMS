# MINI-PROGRAMS roadmap — YH192-Studio

## Final objective
Submit every project separately to Guinness World Records and seek official recognition for each. Each entry needs its own title proposal, accepted scope, prior-art review, reproducible measurement, and required evidence. No official title or record is claimed at the engineering stage.

## Phase 1 — independently verifiable candidates
- Shogi: migrate the complete project under `programs/shogi/`; preserve the C11 rules reference, USI protocol, Linux freestanding profile, DOS COM experiments, tests, size scripts, and historical log.
- Othello: retain the readable rules reference and 1,000 B freestanding Linux move-selector; develop a complete playable candidate.
- Chess: preserve the 0x88 rules reference; reduce move generation, protocol, executable format, and runtime.
- Pong: preserve the complete terminal game and deterministic kernel; minimize the full interaction path.

## Phase 2 — minimize the full delivery chain
- Minimize source, executable headers, loaders, system interfaces, and runtime libraries.
- Minimize the development environment: static files, native toolchains, short Makefiles, no unnecessary frameworks or package managers.
- Compare C, assembly, flat binary, freestanding ELF, DOS COM, and Z80 targets only under matched behavior contracts.
- Retain independent verification even when a production candidate is assembly or machine code.

## Phase 3 — separate Guinness submissions
For each project: research the record landscape; propose a title; obtain official scope and evidence requirements; freeze the contract; reproduce the final binary independently; prepare evidence and witnesses as required; submit the attempt; report certification only after explicit confirmation.

## Phase 4 — extend the series
Tic-Tac-Toe, Nim, Connect Four, Snake, 2048, Tetris, Breakout, Minesweeper, CHIP-8, Brainfuck interpreters, codecs, parsers, and cellular automata.

## Current caution
Existing sizes are development baselines with different behavior scopes and runtime assumptions. A move generator is not a playable game. A reference implementation is not the optimized candidate. Guinness approval and official certification are separate from local size measurements.
