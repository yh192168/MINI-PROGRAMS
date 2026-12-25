# MINI-PROGRAMS — candidate register

Maintained by **YH192-Studio**. Every project is an independent attempt to develop a measurable, reproducible minimum-size program and, subject to Guinness World Records accepting the proposed title and rules, seek official recognition.

Difficulty is an engineering estimate, not a prediction of Guinness acceptance. Every byte result must identify the exact behavior, target, executable format, loader/runtime assumptions, toolchain, tests, and binary hash.

## Requested project ideas

| No. | Project | Minimum behavior contract | Difficulty | Status |
|---:|---|---|:---:|---|
| 1 | Calculator | Read two integers and an operator; perform addition, subtraction, multiplication, and division; define division-by-zero and overflow behavior. | ★★☆☆☆ | 880 B freestanding candidate; 13 tests pass |
| 2 | Tetris | Move and rotate falling pieces, detect collisions, clear completed lines, score, and end the game. | ★★★★☆ | Planned |
| 3 | Maze generator | Generate a seeded random maze with a start and exit; output a connected maze with a valid route. | ★★★☆☆ | Planned |
| 4 | Chess | Play a legal game against a computer opponent. First complete the move-selection prototype; then expand to the agreed rules, input, and end conditions. | ★★★★★ | Active prototype |
| 5 | Music player | Parse or embed a defined sequence of notes and play the melody with documented pitch and duration behavior. | ★★★☆☆ | Planned |
| 6 | Image viewer | Read a defined image format and display its pixels on a documented framebuffer or terminal graphics target. | ★★★☆☆ | Planned |
| 7 | Web server | Accept an HTTP request and return a valid response; define the supported HTTP version, methods, headers, and connection policy. | ★★★★☆ | Planned |
| 8 | Typing game | Display a target phrase, accept keyboard input, and calculate elapsed time, speed, and accuracy. | ★★☆☆☆ | Planned |
| 9 | Sudoku | Generate a valid puzzle with a unique solution, accept player input, and detect completion. | ★★★★☆ | Planned |
| 10 | Shooter game | Accept player movement and firing, update enemies, detect hits, award score, and end the game. | ★★★☆☆ | Planned |
| 11 | Password generator | Generate a password of a requested length from a defined alphabet using an explicitly documented random source. | ★☆☆☆☆ | Planned |
| 12 | OCR | Read a defined image input and recognize a documented character set; publish the font, noise, and image conditions used for testing. | ★★★★★ | Planned |
| 13 | Chat AI | Accept natural-language text and generate context-dependent responses using an actual embedded or bundled language model, not a fixed phrase lookup. | ★★★★★ | Planned |
| 14 | File compressor | Compress and restore files losslessly; define the format, metadata, edge cases, and round-trip tests. | ★★★★☆ | Planned |
| 15 | Operating system | Boot on a documented machine or emulator, initialize a minimal console, accept keyboard input, and process commands. Include the boot path and kernel in the measured image. | ★★★★★ | Planned |
| 16 | Standalone executable program | Boot and perform a defined observable task without a host OS, interpreter, dynamic loader, or external language runtime. Measure the complete bootable image and document firmware assumptions. | ★★★★☆ | Planned |

## Standalone executable versus operating system

These are deliberately separate categories.

- **Standalone executable:** one self-contained bootable program performs one small, externally observable task and then halts or loops. It does not claim to provide an operating-system service layer.
- **Operating system:** a bootable kernel provides an ongoing environment, accepts input, manages basic device interaction, and runs a command or application loop.

A BIOS/UEFI or emulator firmware interface is still a platform dependency and must be documented. Any boot sector, loader, executable payload, and embedded data that are required for the program to boot must be included in the measured image. A raw code snippet that needs an undisclosed loader is not a standalone result.

## Existing series projects

| Project | Current verified candidate | Next milestone |
|---|---|---|
| Shogi | 145 B DOS COM RAM-input pseudo-legal move generator | Reach the 100 B engineering target; then define and implement the smallest complete legal-game contract |
| Othello | 1,000 B freestanding Linux move selector | Build a complete legal-play opponent and minimize it |
| Chess | 4,248 B freestanding Linux FEN-to-legal-UCI candidate | Minimize move generation and complete the declared game contract |
| Pong | 1,728 B freestanding Linux terminal game | Reduce game state, output, syscalls, and binary format |

These sizes have different functional scopes and target assumptions. They are project baselines, not a cross-category ranking and not Guinness certifications.

## Additional backlog

Tic-Tac-Toe, Nim, Connect Four, Gomoku, Checkers, Snake, Breakout, 2048, Minesweeper, Conway's Game of Life, Brainfuck, Forth-like virtual machines, JSON/CSV parsers, Base64, CRC-32, SHA-256, CHIP-8, regular-expression engines, and small codecs remain candidate extensions.

## Development policy

1. Define the behavior contract before optimizing.
2. Build a readable reference and an independent test oracle.
3. Minimize the executable, headers, loader, runtime, system interface, and development toolchain.
4. Keep test dependencies separate from the program being measured; never remove verification merely to lower a byte count.
5. Research prior art and propose a distinct record title for every project.
6. Obtain the official Guinness definition and evidence requirements before treating a candidate as an approved attempt.
7. Preserve every experiment, including failed and larger variants, with source revision, size, hash, and test result.
