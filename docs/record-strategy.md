# Guinness record strategy — MINI-PROGRAMS

**Owner / project identity:** YH192-Studio  
**End goal:** submit each MINI-PROGRAMS project as its own record proposal and seek official Guinness World Records recognition for each.

## Independent record attempts

Every program is a separate potential submission. Candidate titles below are working descriptions, not official titles. Guinness decides whether a title is suitable, how it is worded, what counts, and what evidence is required. No project is described as approved until written confirmation exists.

| Project | Candidate title direction | Present position |
|---|---|---|
| Shogi | [Smallest executable program that plays Japanese Shogi from the standard initial position](../programs/shogi/docs/record-definition.md) | **3,904 B** text-only Linux i386 ELF32 human-vs-CPU executable; 3,944 B earlier no-jump-table i386 baseline; 4,144 B x86-64 alternative; standard-start only; no repetition or complete tournament adjudication; requires Linux i386 ABI support |
| Othello | [Smallest executable program for a complete Othello/Reversi game](../programs/othello/GUINNESS-PROPOSAL.md) | 190 B text-only human-vs-CPU DOS COM, v46; one-byte square input, flips, passes and end result; 8086 |
| Chess | Smallest executable program that plays Chess under a defined legal-play contract | 4,248 B freestanding legal-move candidate; draw-history scope incomplete |
| Pong | Smallest complete single-player computer game / Pong implementation | 1,728 B freestanding Linux TTY game |
| Calculator | Smallest four-operation calculator | Planned; integer/overflow/division behavior to be fixed |
| Tetris | Smallest playable Tetris implementation | Planned; timing, rotations, line clear, and input contract to be fixed |
| Maze generator | Smallest random maze generator | Planned; connectedness and route validity to be verified |
| Music player | Smallest melody player | Planned; tone source, pitch, and timing contract to be fixed |
| Image viewer | Smallest image display program | Planned; input format and output framebuffer to be fixed |
| Web server | Smallest HTTP server | Planned; method, response, and connection scope to be fixed |
| Typing game | Smallest typing speed/accuracy game | Planned; timing and scoring to be fixed |
| Sudoku | Smallest generator and playable Sudoku program | Planned; uniqueness and completion validation to be proven |
| Shooter | Smallest playable shooting game | Planned; controls, collisions, scoring, and end condition to be fixed |
| Password generator | Smallest password generator | Planned; random source and alphabet requirements to be fixed |
| OCR | Smallest OCR program under a defined image/font corpus | Planned; character set and supported image conditions to be fixed |
| Chat AI | Smallest genuinely generative offline chat AI | Planned; model, tokenizer, weights, and prompt/response contract must be counted |
| File compressor | Smallest lossless file compressor/decompressor | Planned; round-trip and corruption behavior to be fixed |
| Operating system | Smallest bootable OS that accepts keyboard input and runs a minimal command loop | Planned; boot stages, kernel, and device behavior included |
| Standalone executable | Smallest self-contained bootable program that runs without a host OS or external runtime | Planned; complete boot image and firmware assumptions included |

A consolidated pair of application drafts, current binary hashes, known exclusions and the official submission path is in [Guinness application drafts](guinness-application-drafts.md). These remain unsubmitted proposals.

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

The current cross-project method and staged optimization plan are documented in [Executable minimization strategy — Othello and Shogi](minimization-strategy.md). The 30/47-byte Othello fragments and 145-byte Shogi generator are component-only results, not playable-game candidates.



The toolchain is part of the engineering problem. Prefer static HTML, plain C, NASM or similarly small assemblers, system calls, flat binaries, and short reproducible scripts. Avoid frameworks, runtime package managers, code generators, and build daemons unless measurements show they are necessary.

Verification dependencies may be larger than the candidate executable. Keep them in a clearly separated test environment and disclose them. Never remove a test merely to make a size claim look better.

## Evidence classes

- **Experimental:** a local candidate or an unverified measurement.
- **Reproduced:** CI or an independent verifier rebuilds the exact binary and passes the declared tests.
- **Submitted:** evidence has been sent under the applicable official process.
- **Approved / certified:** only the status explicitly granted by Guinness.

These terms must not be conflated.
