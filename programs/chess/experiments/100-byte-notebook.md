# Chess 100-byte experiment notebook

## Goal
Find the smallest reproducible executable that plays an interactive chess game, with a hard stretch target of **100 bytes**.

No current candidate meets this target. Do not label a move selector, a fixed output, a chessboard renderer, or a raw routine requiring an undisclosed caller as a playable chess game.

## Baseline matrix

| Candidate | Bytes | Platform | Evidence / scope |
|---|---:|---|---|
| Current MINI-PROGRAMS reference candidate | 3,536 | Linux x86-64 ELF64 | Reproducibly built freestanding FEN-to-legal-UCI program; not interactive |
| ChesSkelet later public claim | 269 (also reported as 268) | Z80 / Sinclair ZX Spectrum | Author-attributed public claim; 2024 TalkChess post; not the current number on the public Guinness page |
| ChesSkelet early public release | 352 | Z80 / Sinclair ZX Spectrum | 2015 Code Golf Stack Exchange answer describes code + data; older version |
| LeanChess Barebone | 288 | 8086 / DOS COM | Full playable interaction and weak NegaMax opponent, but omits input validation, pawn double-step, promotion, en passant, castling, mate/stalemate, repetition, and 50-move rules |
| Guinness public listing | 354 | not specified on the public page | Current published entry names Alejandro García and achievement date 23 September 2022; page warns records may not be immediately updated |

Sources:
- [Guinness World Records listing](https://www.guinnessworldrecords.com/world-records/598436-smallest-chess-computer-programme)
- [ChesSkelet JavaScript port / 268-byte original note](https://github.com/maksimKorzh/chesskelet-js)
- [2024 TalkChess post by the ChesSkelet port author, attributing 269 bytes to Alex García](https://talkchess.com/viewtopic.php?t=83927)
- [2015 Code Golf page: ChesSkelet description and Z80 source](https://codegolf.stackexchange.com/questions/45179/smallest-chess-program/45544)
- [LeanChess source and explicit rule omissions](https://leanchess.github.io/)


## ChesSkelet scope comparison

The 2019 Code Golf Stack Exchange publication describes the program as **352 bytes including code and data**. Its source exposes compile-time switches `gramod` and `feamod`; in the minimal `gramod=0, feamod=0` profile the human move is not compared against the generated legal-move list: the source takes the direct `jr aftsid` path. The same minimal profile omits the feature-gated pawn double-step, promotion, and castling code. The 352-byte line therefore cannot be described as a full orthodox rules arbiter.

In 2024, the author of a JavaScript port said Alex García had supplied a **269-byte** Z80 version (the port README mentions 268 bytes). The exact source/binary and exact feature flags for that smaller count are not included with that claim, so it remains a useful prior-art lead but not a fully reproducible comparison in this repository.

The Guinness public listing still shows **354 bytes**, achieved 23 September 2022. The published page itself says that records may not be immediately updated. Keep these as three different evidence statements: a public 352-byte source listing, a later 268/269-byte author-attributed claim, and the 354-byte Guinness listing. Never treat one as proof of another.

A separate 2015 Code Golf challenge described a different and stricter behavior contract: only legal moves accepted, king safety, promotion, and side-to-move shown; castling and en passant were optional. That challenge is not the Guinness definition, but it is a useful reference when describing what our own game contract actually guarantees.

References:
- [2019 ChesSkelet Z80 source listing and feature switches](https://codegolf.stackexchange.com/questions/45179/smallest-chess-program/45513)
- [2024 post attributing 269 bytes to Alex García](https://talkchess.com/viewtopic.php?t=83927)
- [ChesSkelet JS port README (268-byte original source note)](https://github.com/maksimKorzh/chesskelet-js)
- [Guinness public listing](https://www.guinnessworldrecords.com/world-records/598436-smallest-chess-computer-programme)
- [2015 Code Golf legal-move challenge requirements](https://codegolf.stackexchange.com/questions/45179/smallest-chess-program)

## What the 100-byte claim must mean

The measured object is the exact runnable image, not source characters, ZIP size, compressed payload, or a fragment that needs the rest of a program.

For the first engineering comparison, count the complete binary file including all code and embedded data. Report separately:
- executable payload bytes;
- RAM required during play;
- external ROM / OS services and their exact addresses or APIs;
- required firmware / loader / host environment;
- toolchain and build procedure.

For any ROM-based design, the ROM is a runtime dependency. It may be outside the payload byte count only if the proposed title's official rules accept that arrangement. Do not assume this before Guinness confirms the measurement conditions.

## Playable-game behavior contract

The initial project contract is human vs computer on the normal 8×8 starting position:
1. show enough text to identify the board and current side;
2. accept a human move from the terminal;
3. reject an illegal human move rather than corrupting the position;
4. update the position and alternate turns;
5. calculate and play a computer reply;
6. continue until a terminal game state or an explicit resignation/quit.

The reference implementation remains the correctness oracle. For the orthodox profile, movement, sliding blockers, capture, king safety, promotion, castling, and en passant must be tested. Draw-history rules are kept as a separate adjudication extension until the record definition says whether they are mandatory.

The 100-byte stretch target should not be reached by silently dropping legality. Reduced-rule experiments are welcome, but they must be marked as reduced variants and cannot replace the orthodox playable-game result.

## Platform experiment order

### 1. Z80 / Sinclair family
Primary experiment because ChesSkelet demonstrates compact piece encoding and the ROM already provides keyboard and text output. Candidate targets:
- ZX Spectrum 48K ROM calls (RST 16h character output; system variable LAST_K for keyboard state);
- ZX81 / TS1000 only if a separate code path proves smaller.

The ROM is a disclosed dependency, not free functionality. Count only the code image for an initial engineering metric; report the ROM requirement alongside it and wait for Guinness's formal byte-counting instructions.

### 2. 8086 / DOS COM
A flat COM image has no executable header. LeanChess provides a useful 288-byte code/data baseline. Re-test with a pinned assembler and a DOS-compatible emulator; don't assume the 16-bit ISA is smaller than Z80.

### 3. 6502 / ROM-based machines
Benchmark only if it offers smaller system calls or more favorable memory mapping. The CPU name alone does not make the image smaller.

## Test strategy
- Keep the readable reference engine and existing perft / special-rule tests unchanged.
- For every reduced candidate, document exactly which rules are omitted.
- Use deterministic input traces to test several complete games, invalid moves, promotion, captures, and terminal positions.
- Compare the candidate against the reference on all positions within the declared subset.
- Record byte count, SHA-256, disassembly, tool versions, exact build command, runtime memory, platform calls, and a reproducible test transcript.


### Z80 build results

The Z80 probes assembled successfully using Debian z80asm 1.8-2build1:

| Probe | Size | SHA-256 | What it actually demonstrates |
|---|---:|---|---|
| ROM key echo | **12 B** | `aa3a855d31796a2eaf09952478c38c24e1874878c62b871cc00ecf6ce2335827` | One key read and echo loop |
| Four-key echo | **16 B** | `81ddec00c614600908694dd71a9e325b5fa6536d223382fe7fbb22ecc8d0cff5` | Reads and echoes four characters |
| UCI square-index parser | **43 B** | `6c654d1b33b070cd1b03ca405f577c20b23e409c7fe2191c6cab508fdf519105` | Converts four lowercase coordinate characters to two 0–63 square indices |

The 43-byte parser accounts for 43% of the target budget and does not yet echo, validate, render, maintain the board, check legality, or choose a computer move. The assembler CI verifies its exact byte sequence. A Z80Ex CPU-emulator harness passed all 4,096 source/target square pairs in GitHub Actions run [#52045770978](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52045770978). This emulates the assembled parser and supplies characters through a test double for LAST_K; it does not emulate Spectrum keyboard scanning or prove the complete game. These are component measurements, not a playable chess candidate.

### Integrated 57-byte coordinate-to-board loop

The `move-loop.asm` image combines coordinate input, board-byte movement, and a repeated-input loop in **57 bytes**. SHA-256: `abccc1a9da984f064054bc29dde3b98dbfaf501227f3fcb70e8b397bfd93692b`. It uses a caller-preloaded 64-byte board at `0x9000`, accepts lowercase UCI coordinates from the ZX Spectrum LAST_K system variable, moves the source byte to the destination byte, and repeats. Its emulator harness passed **4,096 / 4,096** source/target pairs in [GitHub Actions run #52046514813](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52046514813).

This is a state-mutation loop, **not chess**: there is no board initialization, rendering, ownership check, move legality, turn enforcement, promotion, check handling, or computer opponent. The 57 B number therefore must not be presented as a playable chess game. It shows that input plus raw board mutation already consume 57% of the 100-byte budget before chess rules and visible output.

## Current status
- [x] 100-byte target recorded in the project README and registry.
- [x] Existing 3,536-byte reference candidate preserved.
- [x] Z80, 8086, and 6502 platform directions identified.
- [x] Public prior-art sources collected.
- [x] Z80 assembler and Z80Ex emulator installed and invoked in CI.
- [ ] Reproducible ChesSkelet baseline rebuilt from a distributable assembly source.
- [ ] First MINI-PROGRAMS Z80 candidate.
- [x] Z80Ex coordinate-parser harness (4,096 / 4,096 index-pair tests); interactive-game harness still not implemented.
- [ ] 100-byte executable candidate.
- [ ] Guinness title definition and byte-counting rules received.

## Engineering note
The 100-byte target is far below the 268/269-byte ChesSkelet public claim and the 288-byte LeanChess COM. The first realistic milestone is to reproduce one published baseline under a pinned toolchain. Any claim of progress below it must then be measured against identical input/output and rule requirements.
