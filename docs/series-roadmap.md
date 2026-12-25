# MINI-PROGRAMS roadmap — YH192-Studio

## Final objective

Submit each project separately to Guinness World Records and seek official recognition for each. Each entry needs its own title proposal, accepted scope, prior-art review, reproducible measurement, and required evidence. No official title or record is claimed at the engineering stage.

## Active projects
- Calculator: first 880 B freestanding Linux candidate verified; reduce parser, decimal output, and syscall overhead while keeping the 13-case oracle.
- Shogi: keep the complete project under \`programs/shogi/\`; continue toward the 100-byte objective, then close the gap between the tiny move-generator profile and a complete playable Shogi engine.
- Othello: retain the 1,000 B freestanding Linux move-selector; develop a complete playable candidate.
- Chess: retain the 4,248 B freestanding FEN-to-UCI candidate; reduce move generation and expand the agreed game contract.
- Pong: retain the 1,728 B freestanding Linux terminal game; minimize state, rendering, and interaction overhead.

## New requested projects
The complete candidate list and behavior contracts are maintained in [programs/ideas.md](../programs/ideas.md). It includes calculator, Tetris, maze generation, Chess, music playback, image viewing, HTTP server, typing game, Sudoku, shooter, password generation, OCR, chat AI, lossless compression, operating system, and standalone bootable executable.

The standalone executable is distinct from the OS: it boots a self-contained payload and performs one observable task without a host OS or external runtime; the OS project must provide a continuing input/device/command environment.

## Minimize the full delivery chain
- Minimize source, executable headers, loaders, system interfaces, runtime libraries, and embedded data.
- Minimize the development environment: static files, native toolchains, short Makefiles, no unnecessary frameworks or package managers.
- Compare C, assembly, flat binary, freestanding ELF, DOS COM, and Z80 targets only under matched behavior contracts.
- Retain independent verification even when a production candidate is assembly or machine code.
- Keep test tooling separate from the measured production executable and disclose all platform services.

## Guinness submissions
For each project: research existing record titles and prior art; propose a title; obtain official scope and evidence requirements; freeze the contract; reproduce the final binary independently; prepare evidence and witnesses as required; submit; report certification only after explicit confirmation.

## Current caution
A move generator is not a playable game. A program that works with a system call is not bare-metal. A standalone boot image is not automatically an operating system. A local size measurement is not Guinness recognition.
