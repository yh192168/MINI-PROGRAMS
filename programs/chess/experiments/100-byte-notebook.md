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

## Updated prior-art scan: 2026-12-27

A more recent and better-documented prior-art candidate was found after the initial notebook was written:

| Program | Bytes | Architecture / format | Documented behavior and limitations | Evidence level |
|---|---:|---|---|---|
| **AttoChess** | **272 B** | Intel 80186, DOS COM | Self-initializes and displays the board, accepts coordinate input, makes a four-ply recursive material-search reply. No castling, en passant, promotion, complete check/checkmate adjudication, or complete move validation. | Source, NASM build instructions, executable hash, listing/disassembly, and scoped SMT/Unicorn evidence published in its MIT-licensed repository. |
| ChessLin | 256 B | x86 DOS COM | Very experimental; half-ply-only AI, no endgame detection, pawns advance one square only, no castling, promotion or en passant; 2600 article says Windows XP SP3 only. | Author-published Phrack #69 assembly listing; no licence statement; no independently rebuilt binary fingerprint located. |
| ChesSkelet | 268/269 B claimed; 352 B published source version | Z80 | Very small engine; published minimal source profile disables user legal-move comparison and feature-gated pawn double-step, promotion and castling. | Later 268/269 B claim is author-attributed, but this repo has not reproduced its exact binary/source revision. |
| LeanChess Barebone | 288 B | 8086 DOS COM | Interactive human-vs-computer, weak NegaMax; reduced rules. | Published source and build instructions. |
| Guinness public entry | 354 B | Public page does not specify a reproducible byte-level package | Officially displayed title and holder; not proof of later unsubmitted hobby projects. | Guinness public listing; page says records may not be updated immediately. |

### AttoChess is the strongest reproducible baseline so far

AttoChess current README records:
- source hash: `f35cd48d7621ff73ec1013d17e9b216bf5564e47efd43691cc6a35dd1c15e5bc`;
- binary: 272 bytes;
- binary SHA-256: `1e395c1e523f900674add7e86639f248c4658678f08c85b0d6bb2652f5657003`;
- NASM 3.02, Intel 80186;
- MIT license, while preserving the inherited LeanChess MIT notice.

The source's reported reductions offer specific techniques worth benchmarking, not blindly copying:
1. stream board output through DOS `INT 29h`, removing a separate output buffer;
2. fold the ASCII coordinate offsets into one wrapping address calculation;
3. keep recursive depth live in CX rather than reloading it;
4. encode pawn direction in the side-to-move colour bit;
5. overlap tables / initialization bytes where both uses have identical required values;
6. use the `BX` page invariant and short `LEA` displacement for move-vector lookup.

AttoChess is a much stronger prior-art baseline than our current 57-byte data-mutation loop, but it remains a **reduced-rule** game. Its 272 bytes include its code and tables; DOS and its interrupts are external dependencies. The project itself does not claim FIDE-complete legality or a Guinness-certified record.

ChessLin's 256-byte source listing is numerically smaller, but it is not a fairer or stronger baseline: its documented behavior is narrower and its licence is not stated. Do not copy that source into this repository without permission.

Sources:
- [AttoChess source, exact 272-byte binary hash, build and limitations (MIT)](https://github.com/Nicholas-afk/AttoChess)
- [AttoChess 272-byte NASM source](https://github.com/Nicholas-afk/AttoChess/blob/main/AttoChess.asm)
- [AttoChess proof-scope and artifact fingerprint](https://github.com/Nicholas-afk/AttoChess/blob/main/proof/README.md)
- [ChessLin Phrack #69 source listing](https://phrack.org/issues/69/linenoise.html)
- [ChessLin 256-byte scope notes](https://manuals.plus/m/45dfa53e52599a3f9e9b66d526f311278119522a63914b9a1a7f6e385743a0a8.pdf)
- [Guinness public listing](https://www.guinnessworldrecords.com/world-records/598436-smallest-chess-computer-programme)

The 100-byte goal is now 172 bytes below AttoChess and 156 bytes below ChessLin. This does not prove impossibility, but it makes clear that the goal needs a materially different architecture, more restrictive rules, or more work delegated to the target environment. Any such delegation must be declared and may be disallowed by Guinness's eventual official measurement rules.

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

### 84-byte terminal display + input + state update

The `text-loop.asm` image assembles to **84 bytes**, SHA-256 `b56ab580656260dd770d3830faad51f19ad5e9f891516879df5730903a6c3dc2`. It displays a preloaded 64-byte ASCII board, reads a move such as `e2e4` through LAST_K, moves one byte in RAM, and redraws the board. [Run #52047163505](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52047163505) passed the Z80Ex integration test: both 72-character boards matched the expected text, all 144 RST 16 outputs were captured, and the 64-byte RAM board matched the expected state after e2e4.

This is the smallest terminal-facing integration currently measured in this branch, but **not a playable chess game**: the starting position is preloaded by the harness, and the program has no legality, turn, special-rule or computer-opponent logic. It uses 84% of the 100-byte target before any of those features.


### 40 B and 48 B direct-symbol terminal board editors

The 40 B image maps two typed ASCII symbols directly to source/destination offsets in a 72-byte board (ASCII 33 + 9*rank + file). The input alphabet covers 64 square positions; three characters require Spectrum Extended mode. The source, physical key mapping and launch assumptions are in [SQUARE-SYMBOL.md](z80/SQUARE-SYMBOL.md).

A **48 B safe-mode variant** prepends RES 3,(IY+1) and RES 3,(IY+48) to clear the BASIC K-mode flag and Caps Lock flag before reading keys. It assumes the standard Spectrum ROM IY base (0x5C3A) and maskable keyboard interrupts enabled. This avoids relying on the mode left by the BASIC command line. Both images still require a preloaded 72-byte board and do no chess-rule validation or computer response.

The active Z80 CI matrix now focuses on the 12/16/43/10/57/84 B component baselines and the 40 B / 48 B direct-symbol variants. The 48 B test starts with K mode and Caps Lock bits set, and checks that they are cleared before key input. Its Z80Ex run is pending.

### 100-byte self-initializing board editor prototype

A new 100-byte Z80 image, `text-loop-100.asm`, now includes more than the earlier board-editor components: it initializes all 64 squares, embeds the 16-byte white starting-piece pattern, generates the black pieces by toggling the ASCII case bit, displays eight rows of eight characters, accepts two direct square-symbol keys, transfers the source byte to the destination, and redraws.

Expected full-image SHA-256: `e0eeb99ff376e315d4992ef4ab4d4081d100a3f032f36cd354fdcf37133839bd`. The expected hex payload has been independently simulated over all 4,096 source/destination pairs: **5,169,152 Z80-subset instructions** executed; both board displays and final RAM matched; 589,824 output bytes checked. The C/Z80Ex harness additionally poisons the board before each run to verify that the binary creates the starting position itself. The independent script is `verify_self_init.py`.

This is a major 100-byte size milestone but **not a playable chess game**. It allows any source/destination square transfer. It contains no legality, piece ownership, turn, special-move, king-safety, checkmate, draw, or computer-opponent logic. It requires Spectrum ROM keyboard and PRINT-A services, a working LAST_K scan, and a compatible keyboard mode. The external ROM and hardware are not part of the flat payload. The expected byte sequence is 100 bytes; the exact source-to-binary match and exhaustive Z80Ex run are now in the active GitHub Actions workflow but are still pending.

## Current status
- [x] 100-byte target recorded in the project README and registry.
- [x] Existing 3,536-byte reference candidate preserved.
- [x] Z80, 8086, and 6502 platform directions identified.
- [x] Public prior-art sources collected.
- [x] Z80 assembler and Z80Ex emulator installed and invoked in CI.
- [ ] Reproducible ChesSkelet baseline rebuilt from a distributable assembly source.
- [x] 100-byte self-initializing board-editor prototype written; not a chess game.
- [x] Z80Ex coordinate-parser harness (4,096 / 4,096 index-pair tests); interactive-game harness still not implemented.
- [ ] successful pinned-assembler rebuild and exhaustive Z80Ex/independent checks for the 100-byte image.
- [ ] Guinness title definition and byte-counting rules received.

## Engineering note
The 100-byte target is far below the 268/269-byte ChesSkelet public claim and the 288-byte LeanChess COM. The first realistic milestone is to reproduce one published baseline under a pinned toolchain. Any claim of progress below it must then be measured against identical input/output and rule requirements.


### Independent execution checks for 40 B / 48 B

A second verification path is now part of the branch: `verify_square_symbol.py`, a minimal Python interpreter for the opcodes used by the two terminal board editors. The local independent instruction model completed all **4,096 / 4,096** moves for both expected byte images, checked both 72-byte output frames and final board RAM, and verified the 48 B mode-flag clears. This interpreter models RST 16 as PRINT-A followed by RET and mocks LAST_K delivery; it is not a full Spectrum or Z80 emulator. The repository CI now runs both this interpreter and the separate Z80Ex C harness against the assembled binaries. The GitHub Actions run for the latest integrated workflow is queued, so no CI pass is claimed yet.
