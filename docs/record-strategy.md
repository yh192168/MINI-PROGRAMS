# Guinness record strategy — MINI-PROGRAMS

**Owner / project identity:** YH192-Studio  
**End goal:** submit each MINI-PROGRAMS project as its own record proposal and seek official Guinness World Records recognition for each.

## Independent record attempts

Every program is a separate potential submission. Candidate titles below are working descriptions, not official titles. Guinness decides whether a title is suitable, how it is worded, what counts, and what evidence is required. No project is described as approved until written confirmation exists.

| Project | Candidate title direction | Present position |
|---|---|---|
| Shogi | Smallest executable program that can play a defined standard-Shogi game contract | 145 B general RAM-input generator baseline; 134 B narrow caller-preprocessed candidate in development; 100 B goal |
| Othello | Smallest executable program that plays Othello under a defined legal-play contract | 54 B DOS COM selector; complete interactive game remains separate |
| Chess | Smallest executable program that plays Chess under a defined legal-play contract | 4,184 B freestanding Linux candidate; repetition/draw-history scope still incomplete |
| Pong | Smallest complete single-player computer game / Pong implementation | 1,608 B Linux TTY candidate; PTY-tested |
| Calculator | Smallest four-operation integer calculator | 540 B stripped NASM Linux ELF candidate; DOS COM profile under test |
| Tetris | Smallest playable Tetris implementation | Playable terminal reference started; tetromino movement, rotation, line clear, score and game-over tests |
| Tic-Tac-Toe | Smallest complete Tic-Tac-Toe program | 3×3 rules and win/draw tests started |
| Connect Four | Smallest complete Connect Four program | 7×6 gravity board and four-in-a-row tests started |
| Nim | Smallest optimal-play Nim program | Single-pile optimal strategy and tests started |
| Game of Life | Smallest Conway cellular automaton | 16×16 finite-board transition core and tests started |
| Maze generator | Smallest random maze generator | Seeded DFS perfect-maze generator and connectivity test started |
| Music player | Smallest melody player | DOS PC-speaker PIT score prototype; emulator port/timing tests started |
| Image viewer | Smallest image display program | PPM P6 parser and ANSI true-colour terminal renderer started |
| Web server | Smallest HTTP server | One-request loopback-only HTTP responder and local integration test started |
| Typing game | Smallest typing speed/accuracy game | Accuracy and net-WPM scoring core started |
| Sudoku | Smallest Sudoku solver / playable program | 9×9 validator and backtracking solver started |
| Shooter | Smallest playable arcade shooter | Abstract non-graphic 10×10 state machine started |
| Password generator | Smallest password generator | Rejection-sampled 62-character selection core started; OS entropy integration required |
| OCR | Smallest OCR program under a defined image/font corpus | Constrained 3×5 monochrome digit recognizer started; not general photo OCR |
| Chatbot | Smallest deterministic chatbot | Keyword-response prototype started; not an LLM |
| File compressor | Smallest lossless file compressor/decompressor | Byte-run RLE codec and round-trip tests started |
| Operating system | Smallest bootable OS that accepts keyboard input and runs a minimal command loop | 512 B BIOS command-monitor prototype started; not a general-purpose OS |
| Standalone executable | Smallest self-contained bootable program that runs without a host OS or external runtime | 512 B verified BIOS boot sector; 14 B direct-VGA and 9 B BIOS-teletype code variants |

## Standalone executable versus OS

The standalone-executable candidate performs one defined observable task and stops or loops. It does not offer a general execution environment. The OS candidate provides a continuing environment, accepts input, manages basic device interaction, and executes commands. They must not be counted as the same category.

A bootable-image submission must state whether its measured file includes the boot sector, loader, payload, data, and metadata. Firmware or emulator services are platform dependencies and must be explicitly documented. A raw machine-code fragment requiring an undisclosed loader does not satisfy the standalone profile.

## Required work for every project

1. Survey existing records and prior art; distinguish record-holder results from hobby-project claims.
2. Define the smallest verifiable behavior that still satisfies the proposed category.
3. Submit a title proposal and obtain Guinness's official definition and evidence requirements before treating the attempt as approved.
4. Freeze the executable scope, platform, input/output contract, runtime dependencies, and byte-counting rules.
5. Build the smallest candidate while keeping a separate readable reference and independent verifier.
6. Record exact toolchain versions, build commands, source revision, binary size, SHA-256, disassembly, and reproducible test evidence.
7. Prepare independent witnesses or other required evidence according to the official guidelines for that attempt.
8. Submit evidence through the approved process and describe a record as official only after Guinness confirms certification.

## Development-environment minimization

The toolchain is part of the engineering problem. Prefer static HTML, plain C, NASM or similarly small assemblers, system calls, flat binaries, and short reproducible scripts. Avoid frameworks, runtime package managers, code generators, and build daemons unless measurements show they are necessary.

Verification dependencies may be larger than the candidate executable. Keep them in a clearly separated test environment and disclose them. Never remove a test merely to make a size claim look better.

## Evidence classes

- **Experimental:** a local candidate or an unverified measurement.
- **Reproduced:** CI or an independent verifier rebuilds the exact binary and passes the declared tests.
- **Submitted:** evidence has been sent under the applicable official process.
- **Approved / certified:** only the status explicitly granted by Guinness.

These terms must not be conflated.
