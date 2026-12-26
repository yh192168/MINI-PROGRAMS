# MINI-PROGRAMS — candidate register

Maintained by **YH192-Studio**. The goal is to propose a distinct, measurable Guinness World Records title for each suitable project. No title is currently approved and no record is certified.

All byte counts are tied to an exact behavior, target, executable format, loader/runtime assumption, toolchain, and test suite. Move selectors, full playable terminal games, DOS COM images, Linux ELF files, and BIOS boot sectors are separate scopes; their byte counts must not be ranked as equivalent programs.

## Active and verified candidates

| Project | Current candidate | Scope and next milestone |
|---|---:|---|
| Shogi | **145 B** DOS COM, 8086 | Caller-supplied RAM mailbox pseudo-legal board-move generator; target 100 B. The full C11 rules engine is maintained separately. |
| Othello | **54 B** DOS COM, 8086 | First-legal-move selector over caller-supplied mailbox RAM; the caller handles PASS/END. A 115 B profile retains explicit PASS/END output. |
| Chess | **3,904 B** Linux x86-64 ELF | FEN input to deterministic first legal UCI move. Continue shrinking and expand the declared playable-game contract before claiming a complete chess opponent. |
| Pong | **1,632 B** Linux x86-64 ELF | Complete interactive terminal Pong against deterministic CPU play; PTY-tested. |
| Tetris | **2,576 B** Linux x86-64 ELF | Complete interactive terminal Tetris with movement, rotation, gravity, drops, line clearing, score, and game over. Piece order is a fixed deterministic cycle, not a randomized bag. |
| Calculator | **848 B** Linux x86-64 ELF | Four arithmetic operations with explicit input/error contract. |
| Tic-Tac-Toe | **480 B** Linux x86-64 ELF | First-empty-square selector with win/draw/invalid-position detection; not a strategic opponent. |
| Nim | **418 B** Linux x86-64 ELF | Normal-play XOR move solver; not an interactive terminal match. |
| Connect Four | **592 B** Linux x86-64 ELF | Gravity-aware first-available-column selector with four-in-a-row and draw detection; not a strategic opponent. |
| Standalone executable | **512 B** BIOS boot sector | One observable bare-metal VGA task; includes the entire 512-byte boot sector and signature, not just the code bytes. |
| Conway's Game of Life | **452 B** Linux x86-64 ELF | 8×8 finite grid, standard B3/S23; single-read/write protocol; 1,206 oracle cases, 3 short-input cases; 541 B streaming alternative. |

## Recent compiler experiment

The Tic-Tac-Toe, Nim, and Connect Four Linux executables were compiled under five GCC profiles, ELF-section metadata was removed consistently, and every output was checked with its independent protocol oracle. The selected profile for all three is `-Oz -flto -fno-inline-small-functions`.

| Project | `-Os` | `-Oz` | `-Oz -fno-inline-small-functions` | Selected |
|---|---:|---:|---:|---:|
| Tic-Tac-Toe | 528 B | 496 B | **480 B** | 480 B |
| Nim | 460 B | 446 B | **418 B** | 418 B |
| Connect Four | 640 B | 608 B | **592 B** | 592 B |

Disabling jump tables alone did not change these sizes. Combining it with `-fno-inline-small-functions` also produced no further reduction. Full measurements and artifacts are in [GitHub Actions run #51893724602](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51893724602).

## Active and verified candidates

| Project | Current candidate | Scope and next milestone |
|---|---:|---|
| 8×8 Perfect Maze | **563 B** Linux x86-64 ELF | Deterministic xorshift32 + DFS; one 32-bit seed in, 64 wall-mask bytes out; 64 connected cells, 63 passages; 135 oracle seeds. |

## Active and verified candidates

| Project | Current candidate | Scope and next milestone |
|---|---:|---|
| Fixed-Phrase Typing Test | **830 B** Linux x86-64 ELF | Terminal challenge; one-read/write variant; 878 B streaming alternative; 5 compiler profiles and score tests. |
| Sudoku Solver | **821 B** Linux x86-64 ELF | 9×9 solver; first-empty backtracking; classifies no/unique/multiple solutions; 991 B MRV alternative; sparse hard puzzle tested. |
| Password Generator | **447 B** Linux x86-64 ELF | Kernel getrandom, 62-character alphabet, rejection sampling without modulo bias; 8 output lengths and invalid-input tests. |
| Compact RLE File Compressor | **762 B** Linux x86-64 ELF | PackBits-style lossless byte RLE for up to 127 bytes; 308 round trips and malformed-stream tests. |
| Tiny One-Request HTTP Server | **898 B** Linux x86-64 ELF | Loopback-only HTTP/1.0; one client, one request, GET 200 / invalid 400; live TCP integration tests. |

## Planned projects

| Project | Minimum behavior contract | Difficulty |
|---|---|:---:|
| Music player | Play a defined sequence of notes and durations through a documented audio interface. | ★★★☆☆ |
| Image viewer | Read a defined image format and display pixels on a documented framebuffer or terminal graphics target. | ★★★☆☆ |
| Shooter game | Accept player movement and firing, update targets, detect hits, award score, and end the game. | ★★★☆☆ |
| OCR | Recognize a documented character set under specified image/font conditions. | ★★★★★ |
| Chat AI | Generate context-dependent replies using an actual bundled or embedded language model, not a fixed phrase lookup. | ★★★★★ |
| Operating system | Boot, initialize basic I/O, accept keyboard input, and process commands. | ★★★★★ |

## Standalone executable versus operating system

These are separate categories.

- **Standalone executable:** one self-contained bootable program performs one observable task and then halts or loops. It does not claim to provide an operating-system service layer.
- **Operating system:** a bootable kernel provides an ongoing environment, accepts input, manages basic device interaction, and runs a command or application loop.

A BIOS/UEFI or emulator firmware interface is still a platform dependency and must be documented. Every boot sector, loader, executable payload, and embedded data required to boot must be included in the measured image.

## Development policy

1. Define the behavior contract before optimizing.
2. Build a readable reference implementation and independent test oracle.
3. Minimize the complete executable image, binary format overhead, loader/runtime assumptions, and system interface.
4. Keep verification dependencies separate from the measured program; never remove correctness tests merely to reduce the byte count.
5. Preserve every experiment—including larger and failed variants—with source revision, exact flags, size, hash, and test result.
6. Research prior art and propose a distinct record title.
7. Obtain Guinness's official title definition and evidence requirements before treating any attempt as approved.
