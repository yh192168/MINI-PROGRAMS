# MINI-PROGRAMS — candidate register

Maintained by **YH192-Studio**. This register distinguishes reference prototypes, optimized candidates, and official record recognition. A working byte count is not an official Guinness result. Every executable measurement must identify its exact behavior, target architecture, binary format, loader/runtime assumptions, toolchain, tests, and SHA-256.

## Active project inventory

| Project | Minimum behavior contract / first scope | Current development status |
|---|---|---|
| Shogi | Defined standard-Shogi move selection and game interface | Active binary-size work; 145 B general RAM-input profile, 134 B narrow caller-preprocessed candidate |
| Othello | Legal Reversi move selection, PASS/END behavior | 54 B DOS COM v24 selector; 115 B PASS/END profile; full game is separate |
| Chess | Legal chess move selection and UCI interface | 4,184 B freestanding Linux x86-64 candidate; draw-history scope incomplete |
| Pong | Complete playable terminal Pong against a CPU | 1,608 B freestanding ELF candidate with kernel/PTY tests |
| Calculator | Signed integer +, -, *, /; 64-bit results and defined errors | 540 B NASM Linux x86-64 candidate; DOS 386 COM profile being validated |
| Standalone executable | One observable task without a host OS or runtime | 512 B verified BIOS boot sector; 14 B direct VGA / 9 B BIOS-teletype code |
| Tetris | Seven pieces, wall kicks, gravity, locking, line clears, score, level progression, and game over | Existing playable POSIX terminal engine and rule tests |
| Tic-Tac-Toe | 3×3 legal moves, win and draw detection | Reference rules and tests |
| Connect Four | 7×6 gravity board, four-in-a-row, draw | Reference rules and tests |
| Nim | Single-pile 1–3 take-away optimal strategy | Reference strategy and tests |
| Game of Life | 16×16 finite-board Conway transition | Reference transition and tests |
| Maze generator | Seeded connected perfect maze | Iterative randomized DFS and connectivity tests |
| Music player | Monophonic PC-speaker melody and duration | DOS PIT/PC-speaker COM prototype; emulator port/timing test |
| Image viewer | PPM P6 24-bit pixels to terminal | P6 parser and ANSI true-colour renderer |
| HTTP server | One-request HTTP response on loopback | Fixed one-request server on 127.0.0.1 only |
| Typing game | Speed and accuracy score from typed text | Scoring core with tests |
| Sudoku | 9×9 validation and deterministic solver | Backtracking solver and puzzle tests |
| Arcade shooter | Non-graphic 10×10 arcade movement/projectile/score | Abstract game-state core and tests |
| Password generator | Unbiased selection from 62-character alphabet | Rejection-sampling core; OS entropy integration remains separate |
| 3×5 OCR | Monochrome 3×5 decimal glyph recognition | Fixed-font digit recognizer; not general photo OCR |
| Tiny chatbot | Deterministic phrase/intent responses | Keyword-based reference; explicitly not an LLM |
| File compressor | Lossless byte encoding and restoration | RLE codec and round-trip/error tests |
| Minimal BIOS monitor | Boot, accept key input, show help, clear, reboot | 512 B BIOS monitor prototype; not a general-purpose OS |
| Gomoku | 15×15 five-in-a-row | Rules core and win/draw tests |
| Checkers | 8×8 men/kings movement and one capture | Initial movement/capture validator; multi-jump and forced-capture rules remain |
| Snake | Grid movement, growth, food, wall/self collision | State engine and tests |
| Breakout | Paddle, ball, bricks, collision, lives and score | Deterministic physics core and tests |
| 2048 | 4×4 slide/merge-once and score | Deterministic board engine and tests |
| Minesweeper | 9×9 seeded mines, adjacency counts and reveal | Board generator and test core; zero-region flood fill pending |
| Brainfuck | Eight standard bytecode commands, loops and I/O | Bounded interpreter, bracket validation and step budget |
| Forth VM | Integer literals, arithmetic and basic stack words | Small stack interpreter and tests |
| CSV parser | Quoted fields, commas and doubled quotes | Single-record parser and field-buffer tests |
| JSON validator | Objects, arrays, strings, numbers and literals | Bounded recursive-descent syntax validator |
| Base64 codec | Standard Base64 with canonical padding | Encoder/decoder and invalid-input tests |
| CRC-32 | CRC-32/ISO-HDLC | Tableless checksum and standard check vector |
| SHA-256 | FIPS 180-4 one-shot 256-bit digest | Reference implementation and known-answer tests |
| CHIP-8 VM | Documented 4 KiB VM opcode subset and 64×32 display | Interpreter core and opcode/drawing tests |
| Tiny regex | Literals, dot, star, start/end anchors | Bounded DP matcher and tests |
| Tiny integer codecs | ULEB128 and ZigZag | Integer encoder/decoder and check vectors |

## Standalone executable versus operating system

These are separate candidate categories.

- **Standalone executable:** a self-contained bootable program performs one defined observable task and then halts or loops.
- **Operating system:** a continuing environment boots, accepts input, provides device interaction, and runs commands or applications.

Firmware and emulator services remain platform dependencies and must be disclosed. Any required boot sector, loader, payload, and embedded data count toward the complete bootable image unless the title definition explicitly says otherwise.

## Additional ideas

Future candidates include more board games, parsers, virtual machines, small interpreters, codecs, media formats, and deterministic algorithms. Every candidate should first receive a small behavior contract and independent tests; only then should its smallest executable be explored.

## Development and evidence policy

1. Define a narrow, testable behavior contract before optimizing.
2. Maintain a readable reference implementation and independent test oracle.
3. Minimize executable bytes, file-format overhead, loader, runtime, system interface, and development toolchain separately.
4. Keep verification dependencies separate from the candidate; never delete tests just to reduce a byte count.
5. Compare like-for-like interfaces. A move selector is not a complete game, and a code payload is not a complete bootable image.
6. Research prior art and ask Guinness to define/approve a title before treating an attempt as an official category.
7. Record source revision, tool versions, build command, binary size, SHA-256, test output, limitations, and failed experiments.
