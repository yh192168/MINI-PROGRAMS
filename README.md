# YH192-Studio — MINI-PROGRAMS

MINI-PROGRAMS is a collection of small, independently verifiable software projects. **The final objective is to submit each project separately to Guinness World Records and seek official recognition for each one.**

Each game has a separately defined function contract and verification path. Board-game move selectors, complete playable engines, terminal games, and bootable images are measured as different profiles rather than compared as if they had equivalent functionality.

## Project website

**[YH192-Studio — MINI-PROGRAMS](https://yh192168.github.io/MINI-PROGRAMS/)**

The site is a static HTML/CSS publication with no frontend framework, package manager, remote script, or runtime JavaScript dependency.

## Projects

| Project | Work directory | Current verified direction |
|---|---|---|
| Shogi | [programs/shogi](programs/shogi/README.md) | **4,144 B** freestanding Linux x86-64 broader-rule text-only human-vs-computer profile; **325 B** DOS 8086 COM v50 reduced-rule interaction prototype (NASM 3.01, no GUI); 331 B v49, 332 B v48, 336 B v46, 340 B v45 and 406 B v22 historical profiles; 583 B DOS ASCII-board variant, 145/209 B move-generator components. The 325 B DOS game omits promotion, hands/drops and king safety |
| Othello | [programs/othello](programs/othello/README.md) | **190 B** complete DOS 8086 COM human-vs-CPU game (v46); separate move-selector components: **47 B** standalone DOS COM with NO_MOVE, **42 B** with first-empty-legal precondition, **31 B** caller-preloaded payload; **424 B** freestanding Linux x86-64 binary selector |
| Chess | [programs/chess](programs/chess/README.md) | **3,536 B** stripped freestanding Linux x86-64 FEN-to-legal-UCI ELF; 8 valid / 7 invalid FEN tests |
| Pong | [programs/computer-game/pong](programs/computer-game/pong/README.md) | **1,124 B** complete freestanding Linux x86-64 terminal game; PTY-tested |
| Tetris | [programs/computer-game/tetris](programs/computer-game/tetris/README.md) | **2,072 B** complete freestanding Linux x86-64 terminal game; PTY-tested; fixed deterministic piece cycle |
| Calculator | [programs/calculator](programs/calculator/README.md) | **848 B** freestanding Linux x86-64 four-operation candidate |
| Tic-Tac-Toe | [programs/tic-tac-toe](programs/tic-tac-toe/README.md) | **480 B** stripped freestanding Linux x86-64 move selector; 1,008 positions tested |
| Nim | [programs/nim](programs/nim/README.md) | **418 B** stripped freestanding Linux x86-64 XOR solver; 506 positions tested |
| Connect Four | [programs/connect-four](programs/connect-four/README.md) | **592 B** stripped freestanding Linux x86-64 column selector; 5,635 reachable positions tested |
| Conway's Game of Life | [programs/life](programs/life/README.md) | **452 B** stripped freestanding Linux x86-64 8×8 simulator (single-read/write); 1,206 oracle cases tested; 541 B streaming alternative |
| Maze generator | [programs/maze](programs/maze/README.md) | **563 B** stripped freestanding Linux x86-64 perfect-maze generator; 135 deterministic protocol cases |
| Typing game | [programs/typing-game](programs/typing-game/README.md) | **830 B** stripped Linux x86-64 terminal typing test; 878 B partial-I/O alternative |
| Sudoku solver | [programs/sudoku](programs/sudoku/README.md) | **821 B** stripped Linux x86-64 solver; distinguishes no, unique, and multiple solutions; 991 B MRV alternative |
| Password generator | [programs/password-generator](programs/password-generator/README.md) | **447 B** stripped Linux x86-64 alphanumeric generator using kernel randomness and unbiased selection |
| File compressor | [programs/file-compressor](programs/file-compressor/README.md) | **762 B** stripped Linux x86-64 lossless RLE compressor/decompressor; 308 round trips tested |
| Web server | [programs/web-server](programs/web-server/README.md) | **898 B** stripped Linux x86-64 one-request HTTP/1.0 server, loopback only; real TCP tests passed |
| Standalone executable | [programs/standalone-executable](programs/standalone-executable/README.md) | 512 B BIOS boot image; 14 B direct-VGA code, 9 B BIOS teletype alternative |

These byte counts apply only to the stated executable format, platform, toolchain, interface, and behavior contract. Othello's **190-byte v46** is the complete human-vs-CPU DOS COM game: it renders the board, validates one-byte square input, applies eight-direction flips, handles forced passes, detects the end, and reports the result. Its 47-byte and smaller candidates are move-selector components that do not apply flips or manage a match. Shogi's **4,144-byte** terminal executable is human-playable from the standard initial position and uses the broader move/drop legality path documented in its project README. The 325-byte DOS v50 profile validates pseudo-legal movement geometry and is the current DOS interaction-size result, but it omits core standard rules and is not equivalent to the 4,144-byte standard-rule-oriented terminal game. Tetris has a 2,072-byte static freestanding Linux x86-64 terminal executable. The fixed piece sequence is deterministic; it is not yet randomized.

## Archived binary packages

The original `smallest-candidates-v1.0.0` release contains six project packages plus a combined bundle. It is an immutable snapshot of the candidates packaged at that release; Tetris and subsequent size reductions are not represented in that v1.0.0 package set.

**[Open the v1.0.0 GitHub Release](https://github.com/yh192168/MINI-PROGRAMS/releases/tag/smallest-candidates-v1.0.0)**  
See [package index and rebuild instructions](packages/README.md), [release manifest](packages/manifest.json), and [release notes](packages/RELEASE_NOTES.md).

## Common engineering policy

1. **One project, one record proposal.** Each entry needs its own title definition, scope, prior-art comparison, and evidence.
2. **Minimize the whole delivery chain.** Reduce executable bytes, binary format overhead, runtime dependencies, build steps, toolchain requirements, and development-environment setup.
3. **Preserve correctness.** Keep readable reference implementations and independent tests even when the compact candidate is written in assembly or raw machine code.
4. **Publish exact conditions.** CPU, operating system, ABI, loader, input/output, RAM, runtime services, toolchain, flags, hashes, and unsupported features must be explicit.
5. **Do not claim certification prematurely.** A project candidate, a submitted application, an approved title, and an officially certified record are different states.

## Build and test

From the repository root:

```sh
make programs-build
make programs-test
make programs-size
make shogi-terminal
make shogi-terminal-test
make shogi-terminal-size
make shogi-terminal-matrix
make -C programs tetris-size
make standalone-build
make standalone-test
make standalone-size
make packages
```

The full program build includes Shogi, Othello, Chess, Pong, Tetris, Calculator, Tic-Tac-Toe, Nim, Connect Four, Conway's Game of Life, the 8×8 maze generator, the fixed-phrase typing test, the Sudoku solver, the password generator, the compact RLE file compressor, and the one-request loopback HTTP server. The test target also runs the reference, compact-protocol, and integration checks. The separate Shogi terminal target builds a freestanding Linux x86-64 text-only human-vs-computer game. Size comparisons remain profile-specific.

See [the record strategy](docs/record-strategy.md), [measurement policy](docs/measurement-policy.md), and [project registry](programs/registry.json).
