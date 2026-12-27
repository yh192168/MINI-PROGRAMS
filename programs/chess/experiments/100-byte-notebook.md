# Chess 100-byte experiment notebook

## Goal
Find the smallest reproducible executable that plays an interactive chess game, with a hard stretch target of **100 bytes**.

No current candidate meets this target. Do not label a move selector, a fixed output, a chessboard renderer, or a raw routine requiring an undisclosed caller as a playable chess game.

## Baseline matrix

| Candidate | Bytes | Platform | Evidence / scope |
|---|---:|---|---|
| Current MINI-PROGRAMS reference candidate | 3,536 | Linux x86-64 ELF64 | Reproducibly built freestanding FEN-to-legal-UCI program; not interactive |
| **ChesSkelet Tiny selected source** | **233 B reported occupied size** | Z80 / Sinclair ZX Spectrum | Public recovery repository records 189 B code + 44 B initialized data; source is preserved, but no fresh assembly or emulator run was performed in that recovery; repository assigns no new licence. This is a source-size report, not a verified contiguous binary. |
| ChesSkelet two-ply variants | 256 B / 257 B reported occupied size | Z80 / Sinclair ZX Spectrum | Public recovery repository contains source for an optimized 256 B candidate and 257 B reference; historical 1,500-position results are reported, not freshly reproduced in this project. |
| ChesSkelet later public claim | 269 (also reported as 268) | Z80 / Sinclair ZX Spectrum | Older author-attributed public claim; superseded as the smallest published size by the later 233 B selected source report, but not itself a current reproducible binary. |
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

### ChesSkelet Tiny is the smallest published size lead; AttoChess remains the reproducible binary baseline

The current [ChesSkelet recovery repository](https://github.com/reeagbo/Chesskelet) reports its selected Tiny edition as **233 occupied bytes: 189 bytes of code plus 44 bytes of initialized data**. The repository also preserves a 256-byte optimized two-ply source and a 257-byte reference source. Its README explicitly describes the repository as a source-recovery snapshot, not a new official release; its testing notes say no fresh assembly or emulator run was performed for the recovery milestone, and no new licence is assigned.

Useful primary files:
- [Tiny 233-byte source](https://github.com/reeagbo/Chesskelet/blob/master/tiny/chesskelet-233.asm)
- [Recovery status and reported occupied sizes](https://github.com/reeagbo/Chesskelet/blob/master/WHERE_WE_ARE.md)
- [Architecture and explicit legality boundaries](https://github.com/reeagbo/Chesskelet/blob/master/docs/ARCHITECTURE.md)
- [Optimization notes](https://github.com/reeagbo/Chesskelet/blob/master/docs/OPTIMIZATION.md)
- [Testing caveats and historical evidence](https://github.com/reeagbo/Chesskelet/blob/master/docs/TESTING.md)

Therefore distinguish three measurement classes:
1. **233 B**: upstream-reported occupied code + initialized data, not a freshly rebuilt contiguous binary in this repository.
2. **272 B AttoChess**: a contiguous DOS COM image that this repository has assembled and fingerprint-verified; its later Unicorn runtime regression is a separate CI job and is not yet confirmed.
3. **354 B Guinness listing**: the public official entry, achieved 23 September 2022. It is not updated automatically for every later hobby project.

The Tiny source is not licence-cleared for copying into MINI-PROGRAMS. We will reference the source and its documented architecture only; no assembly text is imported. It is a valuable design study, not a licence to redistribute the implementation.

### ChesSkelet Tiny techniques worth independently testing

The upstream 233-byte design is not a generic full-rules chess arbiter. Its documented design uses a **0x88 board** (128-byte address space with invalid squares detected by `square & $88`), byte-encoded pieces whose bits simultaneously encode occupancy, colour, pawn/ray behavior, value and king identity, and page-aligned lookup/vector data. It stores piece movement as signed deltas and shares vector lists between piece types. Its human-vs-computer interface uses Spectrum ROM keyboard and character-output routines; the source comments identify `KEY_INPUT` at `$10A8`, and the assembly uses `RST 16` for character output.

The Tiny edition is **single-ply**: it generates black candidate moves, scores captures and a small destination-file preference, with a white attack map used for a compact risk heuristic. The project documentation explicitly cautions that the source does not establish complete FIDE legality, checkmate adjudication, or full input validation. The 256/257-byte two-ply variants use make/unmake and a shallow reply evaluation, but their 1,500-position comparison is historical upstream evidence rather than a fresh test here.

Independent ideas to prototype without copying the upstream assembly:
- 0x88 board indexing, with a separate test proving every edge/offboard delta is rejected.
- Piece encodings whose bits replace separate type/colour/ray tables.
- A single signed-delta table shared by sliders, leapers, and pawns where orientation permits.
- Page-aligned data and implicit zero-filled memory gaps, while counting occupied bytes separately from the load image.
- ROM `KEY_INPUT` (`$10A8`) and `RST 16`, with explicit register/flag contracts and pending-key tests.
- Stack-based move lists and make/unmake to share the same generator between candidate and reply plies.

These are design leads, not a claim that our current 57-byte editor or 133-byte initializer contains chess logic. The **133-byte self-initializing editor is still 100 bytes above target size-wise and has no move generator or opponent**, so it must not be compared as a 133-byte chess engine. The 100-byte target is 133 bytes below the published 233-byte Tiny source size report, before accounting for any differences in game requirements or official measurement rules.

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

### 72-byte terminal board editor (CI pending)

The `text-loop-72.asm` candidate is an expected **72-byte** ZX Spectrum 48K board editor. SHA-256: `f7dc4ad47b1a7c99335a2038154fa18b57735aaaac1e1a5521b2f2cc994bfd80`. It displays the supplied 64-byte ASCII board, reads a lowercase coordinate move through `LAST_K`, moves one byte in RAM, and redraws the board through `RST 16`.

It saves four bytes over the corrected 76-byte layout by placing the display loop first and falling directly into the coordinate-input routine. This removes the `CALL display_board` and its matching `RET`; the move loop jumps back to the start so every position is still displayed.

**Correctness boundary:** this is a board editor, not a playable chess program. It assumes a preinitialized board at `0x9000`, does not validate coordinates or chess legality, enforce turns, or generate a computer reply. An earlier 74-byte draft was rejected because `DEC A` did not convert ASCII rank characters; this version retains the correct `SUB '1'` conversion. GitHub Actions is configured to assemble and compare the entire expected byte sequence, assert 72 bytes, and run the `e2e4` board-update integration test. The latest candidate is queued for CI; its assembled byte count is not yet independently confirmed.

### 68-byte terminal board editor (CI pending)

The `text-loop-68.asm` candidate is an expected **68-byte** ZX Spectrum 48K board editor. SHA-256: `cb89052ac72e4ee0673607b9bbe88525a4b0d8ac61ca3709ad6486931c899bc6`. It displays a 72-byte board buffer, reads a coordinate move through `LAST_K`, moves one byte in RAM, and returns to the display loop.

This version stores each rank as nine bytes: eight ASCII squares followed by carriage return (13). The display loop can therefore stream 72 bytes directly through `RST 16`, replacing the conditional newline logic. Coordinate indexing changes from `rank*8+file` to `rank*9+file`; the multiply-by-nine is implemented as `rank*8 + rank`. The RAM board grows from 64 to 72 bytes, while the executable shrinks by four bytes compared with the 72-byte version.

**Correctness boundary:** it remains a board editor, not a playable chess program. The buffer is preinitialized externally; the program does not validate coordinates or chess moves, enforce turns, or calculate a computer reply. The original 72-byte candidate is retained alongside this experiment. CI now assembles both candidates, checks exact bytes and sizes, and runs the 9-byte-stride `e2e4` test against the 68-byte image. The run is queued; the 68-byte count and runtime test are not yet CI-confirmed.

### 67-byte terminal board editor using ROM string output (CI pending)

The `text-loop-67.asm` candidate is an expected **67-byte** board editor. SHA-256: `c5951ffa1121284eaa9d721ba7d540ab5432dba4bc98b8f288e57f96575e9c7c`. It uses the ZX Spectrum 48K ROM's `PR-STRING` entry at `0x203C`, passing the board buffer in `DE` and `BC=72` (exact payload length), instead of implementing its own display loop.

The RAM layout remains eight rows of nine bytes (eight piece characters plus CR). Coordinate parsing uses `rank*9+file`. This saves one byte compared with the 68-byte direct `RST 16` stream loop, but introduces another ROM entry-point dependency. The routine uses the active output channel; the Spectrum environment must already have a valid screen output stream.

The Z80Ex test installs a small test double at `0x203C` that reproduces the ROM's actual `LD A,B / OR C / DEC BC / RET Z / LD A,(DE) / INC DE / RST 16 / JR` sequence, including the preserved flags across `DEC BC`. It then checks both complete 72-byte displays, the four input keys `e2e4`, and the board state change from offset 13 to 31. This validates the documented instruction sequence and call convention, not the original Spectrum ROM binary itself. The 67-byte image and test are pending GitHub Actions; do not call the result confirmed until CI passes.

### 66-byte terminal board editor (CI pending)

The `text-loop-66.asm` candidate is an expected **66-byte** variant of the 67-byte PR-STRING editor. SHA-256: `d2d9790a22c181213ae1a3370be80482f02994ff33077a05c1927f4f689c59ca`. It changes the final absolute `JP start` into a relative `JR start`, saving one byte while keeping the same display, coordinate parsing, and RAM move.

The existing PR-STRING emulator test is reused unchanged for this binary. It checks the same two 72-byte board displays, `e2e4` input, and memory update. CI is configured to verify the exact 66-byte payload and run this integration test in addition to the 67-, 68-, and 72-byte versions.

**Scope remains unchanged:** the code assumes a preinitialized board, trusts the four coordinate keys, and has no chess legality, turn handling, or computer move. This is still only a terminal board editor.

### 62-byte terminal board editor with stacked input (CI pending)

The `text-loop-62.asm` candidate is an expected **62-byte** ZX Spectrum 48K board editor. SHA-256: `640bc6ac630d92577e3162a8b57dcb975d989c7a0e95eed38b2efae978e42890`. It retains the 72-byte 9-stride board and `PR-STRING` display, but replaces four `CALL getkey` instructions with one four-key input loop that temporarily pushes the four ASCII characters onto the Z80 stack.

After input, four `POP AF` instructions recover the coordinates in reverse order. The two ranks are converted to `rank*9`, the files are added, and the byte is moved. `DJNZ` controls the four-key loop; a final relative `JR start` redraws the board. The existing PR-STRING Z80Ex harness validates this image without modification.

**Scope remains that of a board editor:** no move legality, side-to-move, initial position, special rules, or computer reply. GitHub Actions asserts the exact 62-byte payload and runs two Z80Ex tests. The first checks initial/update board output for `e2e4`; the second tests all **4,096 source/target coordinate pairs independently**, resetting a unique 64-square test board for each pair and comparing both full 72-byte displays and final RAM state. This is exhaustive coordinate-index coverage for the move-editor logic, not chess-move legality. The workflow run is pending.

### 60-byte terminal board editor with 16-byte rows (CI pending)

The `text-loop-60.asm` candidate is an expected **60-byte** ZX Spectrum 48K board editor. SHA-256: `886f91c4b8e16c7d8be5c77c3259ac80bc7ba7be0c6eaa7ae7026ed309f0f737`. It retains the 4-key stack input loop and ROM `PR-STRING`, but changes the board layout from nine-byte rows to sixteen-byte rows.

Each row stores eight visible square characters, seven spaces, then carriage return. The spaces make each row 16 bytes wide; CR is the last byte, so the next rank starts at the left margin. `PR-STRING` prints 128 bytes with `BC=128` exactly. This is a wider terminal layout, but it lets each rank index use `rank*16`, implemented by four `RLCA` instructions; the old nine-stride `rank*8+rank` correction is removed from both source and destination calculations.

The Z80Ex harness tests all **4,096 source/target coordinate pairs independently**, resetting a distinctive 64-square board for each case and comparing both complete 128-byte display streams plus final RAM. A small local instruction-level emulator also ran `e2e4` through the candidate and matched the initial display, updated display, and 128-byte RAM image; this local check is supplementary, not a substitute for GitHub CI against Z80Ex.

**Scope remains that of a board editor:** no legal-move generation, side-to-move, initialization, special rules, or computer reply. The 60-byte candidate is not a playable chess engine or record claim.

### PR-STRING count correction

The previous draft passed 73/129 to the ZX Spectrum ROM `PR-STRING` for 72/128 bytes. That was incorrect. At `$203C`, the ROM executes `LD A,B / OR C / DEC BC / RET Z`; the 16-bit `DEC BC` instruction does **not** modify flags, so the `RET Z` tests the zero result from `OR C` before the decrement. Therefore the call contract is `BC = exact payload byte count`, not payload length plus one. The Z80 sources and expected byte strings are corrected to `BC=72` or `BC=128` accordingly. Earlier results from a local emulator stub that incorrectly set Z after `DEC BC` are discarded; the current local verification uses an exact-count output stub, while GitHub CI uses Z80Ex with the ROM instruction sequence. See the [ZX Spectrum PR-STRING listing](https://k1.spdns.de/Vintage/Sinclair/82/Sinclair%20ZX%20Spectrum/ROMs/zx82%20Standard%20Rom/The%20Complete%20Spectrum%20ROM%20Disassembly.pdf) and [Z80 pair-DEC flag semantics](https://www.z80.de/z80/zip/programming_the_z80_3rd_edition.pdf).

### 58-byte terminal board editor using post-ROM pointer reuse (CI pending)

The `text-loop-58.asm` candidate is an expected **58-byte** ZX Spectrum 48K board editor. SHA-256: `14e189cc5af93ed68d86085e05eafefbbac80b4c7a5631089966e3fa10186e5b`. It uses the 128-byte, 16-stride display buffer (eight squares, seven spaces, CR), with `PR-STRING` called using `BC=128`.

After printing, `PR-STRING` has advanced `DE` from `$9000` to `$9080`; therefore `D` still contains `$90`. The program reuses that high byte with `LD H,D`, builds the target address in `HL` and the source address in `DE`, then swaps the pairs with `EX DE,HL` to move the character. This removes the separate `LD HL,$9000` and index-to-memory conversion in the 60-byte form.

The dedicated Z80Ex harness checks all **4,096 source/target coordinate pairs independently**, resetting a unique 64-square board for each case and comparing both complete 128-byte display streams and final RAM. The corrected local instruction-level emulator also passed all 4,096 pairs with `BC=128`; the GitHub Actions run remains pending.

**Scope remains that of a board editor:** it has no chess legality, side-to-move, initial position, special rules, or computer opponent. It is not a playable chess game or a Guinness candidate.

### 57-byte terminal board editor with source-first pointers (CI pending)

The `text-loop-57.asm` candidate is an expected **57-byte** ZX Spectrum 48K board editor. SHA-256: `4702d70c9c7a0b49830cba0fbf9a5ea922e91b91a55dc9774b214d71520ebf60`. It keeps the 128-byte 16-stride board and calls `PR-STRING` with `BC=128`.

The previous 58-byte version built the destination pointer in `HL` and source in `DE`, then used `EX DE,HL` before reading the source. This version reverses that assignment: it builds the source pointer in `HL` and destination in `DE`, allowing `LD A,(HL)` and source clear to happen before the single register exchange. That removes one byte without changing the 4-key stack input or 16-byte row layout.

The dedicated Z80Ex harness checks all **4,096 source/target coordinate pairs independently**, comparing both full 128-byte display streams and final RAM. The expected binary is 57 bytes, SHA-256 as above; GitHub Actions has been updated to assemble it, compare the entire byte sequence, assert its size, and run the exhaustive test. A separate local instruction-level emulator, with the correct `PR-STRING` count and unchanged flags across `DEC BC`, also passed all **4,096/4,096** coordinate pairs (6.0 s), checking both 128-byte display streams and final RAM. This is supplementary to the Z80Ex CI, which is still pending.

**Scope:** still only a board editor. It has no chess move rules, legality checks, turns, initial-position setup, or computer reply.

### 135-byte self-initializing terminal board editor (CI pending)

The `text-loop-135-init.asm` candidate is an expected **135-byte** ZX Spectrum 48K program. SHA-256: `63e0956cfdc72b6bbe86f0dae9cf77a361e4e24b07581579d319b480d76f7381`. Unlike the 57-byte editor, it does not require a preloaded board: at startup it fills a 128-byte 16-stride display buffer, writes the eight carriage returns, copies the white and black back ranks from one eight-byte data string, and generates both pawn ranks. It then falls through into the same PR-STRING display and four-key raw-move loop.

Board layout: each rank contains eight square characters, seven spaces, and CR. The `LDIR` blank-fill starts from one seeded space and propagates it across 128 bytes; a short `ADD HL,DE` loop writes CR at offsets 15, 31, ..., 127. The back-rank data string is stored once in lowercase; the white-copy loop applies `AND $DF`, while the black side uses `LDIR`. The pawn loop writes `P` to the white row and `p` to the black row.

The Z80Ex test starts with the entire board buffer poisoned (`0xA5`) for every run, then tests all **4,096 source/target coordinate pairs independently**. It verifies the program self-initializes the exact standard ASCII position, emits the initial 128-byte display, accepts the four keys, performs the byte move, emits the updated display, and leaves matching RAM. A separate local instruction-level emulator assembled the planned 135-byte image and passed all **4,096/4,096** coordinate cases (about 1.1 seconds), including arbitrary poisoned starting RAM, both complete displays, and final board RAM. GitHub Actions assembles the source independently, checks the expected 135-byte payload byte-for-byte, and runs the same exhaustive Z80Ex test; that CI result is still pending. This is a self-initializing board editor, not yet a chess engine: it still has no legal-move validation, turns, check handling, or computer reply.

### 133-byte self-initializing terminal board editor using EXX (CI pending)

The `text-loop-133-init.asm` candidate is an expected **133-byte** ZX Spectrum 48K self-initializing board editor. SHA-256: `21bbf001e34a83cae75c4ec3b3d5b634c696059cd71f3619713bcff8d74b8315`. It is two bytes smaller than the 135-byte version.

The reduction is in the back-rank initializer. The 135-byte version separately copies a single lowercase string to the white row with a conversion loop, then copies it to the black row with `LDIR`. The 133-byte version stores uppercase `RNBQKBNR`, sets the white destination in the main DE register bank and the black destination in the alternate DE' bank via `EXX`, then copies one character to white, applies `XOR $20`, and copies the lowercase form to black. `EXX` switches the pointer bank while the main B counter remains available to `DJNZ`.

The local instruction-level emulator passed all **4,096/4,096** coordinate pairs (about 1.5 seconds), including board initialization from poisoned RAM, both 128-byte displays, and final RAM state. CI independently assembles the 133-byte source, compares every byte, asserts size, and runs the corresponding Z80Ex exhaustive test. The hosted run remains pending.

**Scope:** this is still a self-initializing board editor only. It has no legal-move checks, side-to-move, check/checkmate, special moves, or computer reply. Its 133-byte size is above the 100-byte target.

### Independent 0x88 knight generator prototype (42 bytes; CI pending)

The new `engine-prototypes/knight-0x88.asm` is a **42-byte** Z80 subroutine that independently implements one real chess-engine primitive: pseudo-legal knight destination generation. It receives the source square in `B`, the side-to-move colour bit in `IXH` (0 for white, 2 for black), and an output-list pointer in `DE`. It uses the 0x88 board page at `$7F00`, reads eight signed knight deltas from an embedded table, rejects off-board destinations with `AND $88`, skips friendly-occupied destinations, and emits empty/enemy destinations. On return, `DE` points just past the generated byte list.

Expected assembled bytes: **42**. SHA-256: `e9c8bc2ad1d193239cd7608ceaa16a1617962a9b2a953e068cfc17379b4e7dad`. The output consists of square indices, not a full encoded move record. This code is an independent implementation of the general 0x88 idea, not copied from the unlicensed ChesSkelet source.

`test_knight_0x88.c` runs **3,072 Z80Ex cases**: all 64 source squares, all eight knight directions, both side masks, and empty/friendly/enemy occupancy at the selected target. Every invalid 0x88 cell is poisoned with an opposing piece so the test catches a missing edge check. The test compares the complete ordered destination list and the returned `DE` length. A separate local instruction-level emulator also passed all **3,072/3,072** cases (about 0.2 seconds), including the `CP IXH` opcode path. GitHub Actions is configured to assemble the exact 42-byte image, verify every byte, and run the Z80Ex test; the hosted runner result is pending.

**Scope:** this is only one move-generation primitive. It does not scan a board, generate moves for other pieces, validate check/king safety, read human input, choose a computer move, or play a game. The next independent components are slider rays, pawn direction/captures, and a shared board scan; each must be tested before integration.

### Independent 0x88 sliding-ray generator prototype (59 bytes; CI pending)

The new `engine-prototypes/slider-rays-0x88.asm` is a **59-byte** shared Z80 subroutine for rook, bishop, and queen rays. It accepts the address of a zero-terminated signed-vector list in `HL`, a source square in `B`, a side colour bit in `IXH` (0 or 2), and an output-list pointer in `DE`. The routine loads each signed delta into `IXL`, resets the ray cursor to the source, and steps one square at a time using the 0x88 off-board mask. Empty destinations are emitted and the ray continues; a friendly piece blocks without emission; an enemy is emitted as a capture candidate and terminates that ray.

The same 40-byte code body is used with three embedded vector tables: rook (4 directions), bishop (4 diagonals), and queen (all 8 directions). Their table offsets in the flat image are 40, 45, and 50 bytes from the load address. Expected total image: **59 bytes**. SHA-256: `12afae0a0df31471caa5a559c155be1b66507527f240f00d4696e1fd5f227615`.

`test_slider_rays_0x88.c` executes **43,008 Z80Ex cases**: all 64 source squares, all 16 direction entries across rook/bishop/queen tables, seven blocker distances, both sides, and empty/friendly/enemy blocker states. It compares the ordered generated destination list against an independent ray walker and checks the returned `DE` end pointer. Every invalid 0x88 square is prefilled with an opposing piece so missing edge checks are exposed.

A separate local instruction-level emulator passed all **43,008/43,008** cases (about 5.5 seconds), using the same 59-byte instruction sequence and an independent ray-walking oracle. The test case-count macro was corrected before CI submission to 43,008. GitHub Actions is configured to verify every machine-code byte, exact 59-byte size, and run the Z80Ex harness; hosted CI remains pending.

**Scope:** these are pseudo-legal destination generators only. They do not handle pins, checks, king safety, pawn rules, turns, input, move choice, or a complete game. The slider routine shares a general ray loop across piece classes but is not yet integrated with the knight routine.

### Independent 0x88 pawn generator prototype (77 bytes; CI pending)

The `engine-prototypes/pawn-moves-0x88.asm` candidate is an expected **77-byte** Z80 subroutine. SHA-256: `d3bf344d4bd64d897b25cd7b398121b96c3d50e3aa58892bb85f1d273e409c1c`. It has separate white and black entry points that set `IXL` to `+16` or `-16`, while `IXH` carries the side bit used for occupancy checks. It emits a one-square forward move only when the target is empty, and emits each diagonal only when occupied by an enemy piece. The board is 0x88 page `$7F00`; the output is an ordered list of square indices in `DE`.

The routine deliberately omits double pawn pushes, promotion, en passant, check/king-safety, turn management and game search. It is a pseudo-legal pawn destination generator only.

`test_pawn_moves_0x88.c` runs **1,152 Z80Ex cases**: all 64 source squares, both colours, three destination classes (forward/left diagonal/right diagonal), and three target occupancies (empty/friendly/enemy). It checks destination order and the returned output-pointer length. A separate local instruction-level emulator passed all **1,152/1,152** cases (about 0.04 seconds). The CI workflow assembles the exact 77-byte image, asserts every byte and total length, and runs the Z80Ex test; hosted CI is still pending.

### Independent 0x88 shared knight/king leaper generator (48 bytes; CI pending)

The `engine-prototypes/leaper-0x88.asm` candidate is a **48-byte** shared routine for knight and king one-step moves. It takes a vector-list pointer in `HL`, source square in `B`, side bit in `IXH`, and output pointer in `DE`. The common 30-byte code applies one 0x88 edge check and friendly/enemy occupancy test to every vector. It includes two 9-byte tables: knight offsets at image offset 30, and king offsets at image offset 39. A caller chooses the table by setting `HL`; no separate king generator body is needed.

Expected binary SHA-256: `b7da5a01f63d0aa3a129411f24d8cd65828e05f057d23a9af0537b46cc6d21e6`. This is 48 bytes for two move classes, compared with 42 bytes for a standalone fixed-table knight routine; the shared form saves code if both are needed.

`test_leaper_0x88.c` runs **6,144 Z80Ex cases**: 64 source squares × 2 vector classes × 8 deltas × 2 sides × 3 destination occupancies. A separate local instruction-level emulator passed all **6,144/6,144** cases (about 0.41 seconds), comparing the ordered destinations and output length. GitHub Actions assembles and verifies the exact 48-byte image and runs the Z80Ex harness; hosted CI is pending.

**Scope:** king destinations are pseudo-legal adjacent squares only; this does not establish that moving a king leaves it safe. The shared leaper routine does not handle pins, check, board scanning, side management, input, AI or a complete game.

### 119-byte 0x88 board scan and move-generator dispatcher (CI pending)

The `engine-prototypes/scan-dispatch-0x88.asm` integration prototype is **119 bytes** (SHA-256 `66a0de5a7c9cffd9cfdb81185e17391b944123c18b2dcd8a9fdcf1960f19ef04`). It scans all 64 valid 0x88 squares, skips off-board gaps, selects pieces matching `IXH` (white 0 / black 2), emits the source square, then dispatches by piece bits to one of the independently implemented pawn, slider-ray, or knight/king-leaper modules. It terminates each source group with `$88` and returns `DE` pointing after the complete candidate list.

The dispatcher is a **module, not a standalone executable**. It expects four binary images to be loaded at documented fixed addresses: scanner `$7530` (decimal 30000), pawn `$7600`, slider `$7700`, and leaper `$7800`. The latter three modules are 77, 59 and 48 bytes respectively, so the separately counted combined payload is 303 bytes, not 119 bytes. This excludes any host ROM or machine services and does not define an interactive chess game. The individual module entry points and vector-table offsets are fixed by the harness.

`test_scan_dispatch_0x88.c` loads all four modules, starts with the standard position and then runs **128 deterministic random positions**, testing both sides in every position: **258 board/side scans**. It compares the full ordered list of source squares and pseudo-legal target squares against an independent C reference generator. A separate local instruction-level emulator passed all **258/258** scans, with byte-for-byte matching output (standard opening: 44 bytes per side). It also measured 119 bytes for the scanner image and SHA-256 above. During harness review, a shared file-length variable was found to overwrite the scanner length when loading the last module; this was fixed by retaining the 119-byte scanner length separately. The Z80Ex GitHub workflow assembles the image, verifies all 119 bytes and exact size, and runs the integration test; the latest hosted CI run is pending.

**Scope:** this is the first cross-component integration, but still only pseudo-legal move enumeration. It does not reject pinned moves, determine whether a king is in check or would move into check, maintain turns, validate human input, apply a selected move, or generate a computer reply. The combined module set is not yet a playable engine.

### 45-byte 0x88 king-square pseudo-attack detector (CI pending)

The `engine-prototypes/king-attacked-0x88.asm` candidate is a **45-byte** Z80 subroutine at load address `$7918` (decimal 31000). SHA-256: `042a2df0349d6acec3ebbacf933f8aefe029f8e74d683bc6b0e5529fa8d88f12`. Entry: `A` contains the square to query and `IXH` contains the attacking side bit (white 0 / black 2). It calls the 119-byte board scanner at `$7530`, which in turn calls the pawn/slider/leaper modules, then searches the grouped destination list for the queried square. It returns `A=1` if found and `A=0` otherwise. The generated candidate buffer starts at `$9A00`; `$BFFF` is a scratch byte for the target square.

The test places the opposing side's king on each queried square, then checks whether the attacking side's pseudo-legal destination list includes that square. This is important for pawns: a pawn attacks diagonally, not forward, and the generated attack list must see the king as the occupied enemy target. `test_king_attacked_0x88.c` checks **4,224 cases**: the standard starting position plus 32 deterministic random positions, all 64 squares, and both attacking colours. It compares the detector's Boolean result against an independent C geometric attack oracle.

A separate local instruction-level emulator passed all **4,224/4,224** cases. During initial debugging, the manually entered local byte stream mistakenly used `LD A,(nn)` where the assembly source specified `LD (nn),A`; the byte stream was corrected to opcode `$32`, and the local test was rerun successfully. The final image SHA above and CI expected bytes use the corrected `$32` encoding. The Z80Ex workflow assembles the 45-byte detector and runs the same 4,224-case harness using the scanner and its three generator modules; hosted CI is pending.

**Scope:** this detects whether a queried square is reached by an opponent's pseudo-legal piece movement, including pawn diagonals and king adjacency. It is not a complete legal-move filter: it does not account for the candidate move exposing the moving side's king, pinned-piece move legality, castling, en passant, promotion or turn/state transitions. It is a building block for king-safety analysis, not a finished chess engine.

### 20-byte 0x88 make/unmake primitives (CI pending)

The `engine-prototypes/make-unmake-0x88.asm` image is **20 bytes** total: a 12-byte `apply_move` entry at offset 0 and an 8-byte `undo_move` entry at offset 12. SHA-256: `a267669ce4179aae2e8b3c05972be64f871963ac9c881bef780983ff5f7303b6`.

Both entries use the board page `$7F00`, with source square in `B` and destination in `C`. `apply_move` returns the captured destination byte in `A`, writes the source piece to the destination, and clears the source. `undo_move` accepts that captured byte in `A`, restores it at the destination, and moves the current destination piece back to the source. It intentionally performs no move validation; callers must supply valid square indices and preserve the captured byte.

`test_make_unmake_0x88.c` checks all **4,096 source/target pairs** on a distinct 0x88 test board. It verifies the returned captured byte, the exact board after apply, complete 256-byte board restoration after undo, and stack balance. A separate local instruction-level emulator passed all **4,096/4,096** pairs. GitHub Actions assembles the exact 20-byte image and runs the Z80Ex harness; hosted CI is pending.

**Scope:** this is the board-state mutation primitive needed by a make/test/unmake legal-move filter. It does not choose moves, validate geometry, enforce turns, or check king safety on its own.

### 122-byte integrated pseudo-to-legal filter (CI pending)

The `engine-prototypes/legal-filter-0x88.asm` image is an expected **122 bytes** at load address `$7B00`. It composes the previously tested modules into a candidate legality test: generate the current side's pseudo-legal move groups; skip any candidate that captures the opposing king; apply a candidate using `make-unmake` at `$7A00`; locate the moving side's king using `find-king` at `$7A20`; switch `IXH` to the opponent; call `king-attacked` at `$7918`; restore the side; and either undo/reject or undo/emit the source/target pair. The legal output is a flat list of `[source,destination]` pairs terminated by `$FF` at `$B000`.

The full module group required at runtime is **531 bytes**: filter 122 + scanner 119 + pawn generator 77 + slider generator 59 + shared knight/king leaper 48 + attack detector 45 + make/undo 20 + king locator 41. These are separate images with fixed load addresses (`$7B00`, `$7530`, `$7600`, `$7700`, `$7800`, `$7918`, `$7A00`, `$7A20`). The 122-byte filter is not a standalone chess program; the complete 531-byte group still expects the board to be initialized in RAM and has no keyboard interface, turn loop, or computer move-selection logic.

`test_legal_filter_0x88.c` compares the complete ordered legal-move list against an independent C make/test/unmake reference. It uses the standard start position, 64 deterministic random positions with one king per side, and six curated cases: a pinned white rook, a king stepping onto a rook-controlled square, a king capturing a rook-protected pawn, the corresponding pinned black rook, a black king stepping onto a rook-controlled square, and a bishop check. Both sides are tested for every position, for **142 position/side cases**. The harness also checks that the entire 256-byte board is restored and the stack returns to its initial balance after filtering.

The GitHub Actions workflow assembles and byte-compares the 122-byte image, runs the C/Z80Ex integration test, and verifies all dependency image sizes. The current hosted run is queued; no Z80Ex pass is claimed yet. The test is deliberately stricter than the earlier per-module tests because it exercises nested calls, state preservation, attack detection, and make/unmake in one execution.

**Rule boundary:** the current pawn generator only supports one-square forward moves and diagonal captures. Castling, en passant, promotion, two-square pawn pushes, repetition, draw rules, and a human/computer game loop are still absent. This filter enforces king safety for the generated candidate set; it does not make the current project a complete playable chess computer.

### 8-byte deterministic first-legal-move selector (CI pending)

The `engine-prototypes/select-first-legal-0x88.asm` image is **8 bytes** at `$7C00`. Entry: `HL` points to a flat `[source,destination]` pair list terminated by `$FF`. If non-empty, it returns the first pair in `B` and `C`, with `Z=0`; if empty, it returns immediately with `Z=1`. It does not modify the board or score moves. This is a deliberately minimal deterministic computer policy: select the first move from the legal list.

`test_select_first_legal_0x88.c` checks **4,097 cases**: all 64×64 source/target square pairs and the empty-list case. It verifies `B/C`, the Z flag, the resulting `HL` position, and stack balance. GitHub Actions assembles and byte-compares the exact 8-byte image and runs the Z80Ex test.

The integrated `test_legal_filter_0x88.c` now loads the selector after the legal filter and verifies that every one of the **142** standard/random/curated board-side cases both produces the reference legal list and selects the first pair from it (or reports no move when the list is empty). This checks the whole flow from scanning and make/unmake through king-safety filtering to computer move selection.

The complete code module group with first-move selection is **539 bytes** (the prior 531-byte legal filter group plus the 8-byte selector). It still expects a preinitialized board, and no user-input/turn/game loop is present.

### 17-byte black first-legal-reply wrapper (CI pending)

The `engine-prototypes/black-first-legal-reply-0x88.asm` image is **17 bytes** at `$7C20`. It hard-selects black (`IXH=2`), calls the 122-byte legal filter at `$7B00`, points `HL` at the resulting list `$B000`, calls the 8-byte selector at `$7C00`, returns immediately with `Z=1` if the list is empty, or calls the make routine at `$7A00` to apply the selected first legal move. It returns `B=source`, `C=target`, `A=captured piece`; no move leaves the board unchanged.

Expected image SHA-256: `9267af7a11e8d58337657f67f096e99d3759315ac5cb24e74e87e018e1b8b9ca`. The wrapper is a genuine but deliberately weak computer policy: it always picks the first move in board-scan/vector order; it does not score or search.

The integrated `test_legal_filter_0x88.c` loads the wrapper and verifies, for every black-side test position, that the chosen B/C pair is the first pair in the independent C legal list, that `A` is the captured byte, and that RAM equals the expected board after applying that move. A seventh curated position is a black checkmate (`Ka8` boxed by `Qb7` protected by `Kc6`); for that position the wrapper must return with `Z=1` and leave the board unchanged. The full suite is now **144 board/side cases**: standard start + 64 seeded random positions + 7 curated positions, both colours. The separate selector harness checks 4,097 list cases.

The complete current module group for black's first legal reply is **556 bytes**: legal filter 122 + scanner 119 + pawn 77 + slider 59 + leaper 48 + attack detector 45 + make/undo 20 + king locator 41 + selector 8 + black-reply wrapper 17. It still requires a preinitialized board and has no human input, display/terminal loop, or opponent search.

GitHub Actions assembles and compares the exact 17-byte wrapper image, then runs the stand-alone selector and integrated legal-filter/black-reply tests. The latest hosted run is queued; no Z80Ex pass is claimed yet.

### 44-byte ZX Spectrum coordinate input parser

`engine-prototypes/uci-input-0x88.asm` is **44 bytes**. It calls Spectrum ROM `KEY_INPUT` at `$10A8` four times for lowercase `a1h8`-style coordinate input, echoes each character through `RST 16`, preserves the returned key and flags around the echo call, and converts each coordinate to a 0x88 square byte. It returns `D=source`, `E=destination`. It does not itself reject malformed file/rank characters; the legal-pair matcher rejects coordinates which do not match a generated move.

`test_uci_input_0x88.c` exercises all **4,096** valid source/target coordinate combinations against ROM stubs, checking the two returned square bytes, four echoed characters, keyboard-buffer pointer and stack balance. GitHub Z80Ex CI is configured; the latest run is queued, so no hosted pass is claimed.

### 22-byte legal-pair matcher and 30-byte human turn

`match-legal-pair-0x88.asm` is **22 bytes**. It compares `D/E` against the flat `[source,target,...,$FF]` legal-pair list, returns `C=1,Z=0` on a match, and `C=0,Z=0` when absent (including an empty list). The distinct no-move status is supplied by `human-turn-0x88.asm`, which checks the legal list terminator before reading input.

`human-turn-0x88.asm` is **30 bytes**. It asks the legal filter for white moves, returns `Z=1,C=0` if no legal move exists, reads and echoes four coordinate characters, returns `Z=0,C=0` for an invalid move, and applies a valid move with the 20-byte make routine (`Z=0,C=1`, captured byte in `A`). This makes invalid input retryable without confusing it with checkmate/stalemate termination.

`test_match_legal_pair_0x88.c` checks all 4,096 coordinate pairs against a one-pair list, all 4,095 non-matching pairs, and the empty-list case. `test_human_turn_0x88.c` checks valid pawn/knight moves, a legal rook capture, an unsupported two-square pawn push, a blocked move, an empty pawn diagonal, and the no-legal-white-moves early exit. GitHub Z80Ex CI is configured; latest run is queued.

### 75-byte standard-position initializer

`init-position-0x88.asm` is **75 bytes**. It clears all 256 bytes of the 0x88 page at `$7F00`, then writes the four starting ranks using a single 32-byte piece table and `LDIR`. White is placed at ranks 1/2 (`$00/$10`) and black at ranks 7/8 (`$60/$70`). A harness review caught that `LDIR` clears `BC` after each copy; the following 8-byte copies now set `C=8` (not `B=8`) so each copy is exactly eight bytes.

`test_init_position_0x88.c` starts with 16 different poisoned 256-byte RAM patterns and verifies byte-for-byte that every run produces the exact standard starting board with all offboard 0x88 cells zeroed. Z80Ex CI is configured; latest hosted run is queued.

### 81-byte top-down ASCII board renderer

`display-board-0x88.asm` is **81 bytes**. It scans from `$7F70` (rank 8) down to `$7F00` (rank 1), prints `rnbqkbnr` at the top and `RNBQKBNR` at the bottom, uses `.` for empty squares, and emits CR after each rank through `RST 16`. The reverse 0x88 row stride is `SUB $18`, because adjacent rank bases differ by 16 and eight files are printed. An exact-byte test initially expected `RLCA` opcodes; the source uses `RRCA` to extract the high nibble, and the CI byte assertion has been corrected to match the actual `0F` opcodes.

`test_display_board_0x88.c` checks **17 boards** (the standard position plus 16 patterned positions), all 72 printed characters, piece case, dots, row breaks, unchanged RAM and stack balance. Z80Ex CI is configured; latest hosted run is queued.

### 34-byte terminal game loop (reduced rules)

`game-loop-0x88.asm` is **34 bytes**. Its `game_start` entry calls the standard-position initializer and board renderer. It then loops through: white human turn; retry on invalid input; render the updated board; black first-legal reply; render again; repeat. If either side has no legal move, it prints `#` and returns. This is a terminal-only interface using Spectrum ROM keyboard and character output.

`test_game_loop_0x88.c` now verifies both startup and a deterministic end-to-end mate sequence. Startup begins from poisoned RAM and must create/render the standard board before reaching the turn loop. The mate sequence starts from a curated position, enters an invalid `a1a1` move first (requiring a retry), then plays `b6b7` (`Qb7#`), verifies the updated board display, detects no black legal moves, prints `#`, and returns with balanced stack and the keyboard pointer advanced by eight characters. This is an integration test design; the current GitHub-hosted Z80Ex run remains pending.

### Current integrated module size and rule boundary

The current terminal-game module set is **842 occupied bytes** by summing the independently assembled code images: game loop 34 + initializer 75 + renderer 81 + human turn 30 + coordinate parser 44 + pair matcher 22 + legal filter 122 + scanner 119 + pawn 77 + slider 59 + shared leaper 48 + attack query 45 + make/undo 20 + king locator 41 + selector 8 + black reply wrapper 17. The modules are located at fixed addresses in a ZX Spectrum-style environment, so this sum is not yet a single contiguous load image or a byte-count result under Guinness rules.

The playable test profile is intentionally reduced: pawns move one square forward or capture diagonally; pawn double pushes, promotion, en passant, castling, repetition, draw counters, and complete FIDE adjudication are not implemented. Black's opponent chooses the first legal move in scan/vector order (no search or evaluation). The no-legal-move marker `#` does not distinguish checkmate from stalemate. Spectrum ROM keyboard/output routines are external runtime services and must be disclosed separately.

## Current status
- [x] 100-byte playable-game target and measurement/evidence assumptions documented.
- [x] ChesSkelet Tiny 233-byte occupied-size report and 256/257-byte two-ply source reports documented with evidence limits; no unlicensed source copied.
- [x] External MIT-licensed AttoChess 272-byte reduced-rules DOS COM source preserved; exact assembly and binary fingerprints passed in Actions run [#52048266143](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52048266143).
- [ ] AttoChess Unicorn differential runtime regression (hosted queue pending).
- [x] 57-byte preinitialized-board editor and 133-byte self-initializing-board editor added; local instruction-level tests passed 4,096/4,096 pairs for each.
- [ ] Z80Ex CI verification of board-editor images (hosted queue pending).
- [x] Independent knight, slider-ray, pawn and shared knight/king leaper generators added with exhaustive local instruction-level test results.
- [x] 119-byte 0x88 board scanner/dispatcher; local emulator passed 258/258 board/side scans.
- [x] 45-byte pseudo-attack detector; local emulator passed 4,224/4,224 board/square/attacker-side queries.
- [x] 20-byte make/unmake pair; local emulator passed 4,096/4,096 source/target cases.
- [x] 41-byte king locator; local emulator passed 260/260 cases.
- [x] 122-byte king-safety legal filter with curated/random reference suite; hosted Z80Ex verification pending.
- [x] 8-byte first-move selector and 17-byte black first-legal-reply wrapper.
- [x] 44-byte Spectrum coordinate parser, 22-byte pair matcher and 30-byte white human-turn wrapper.
- [x] 75-byte standard-position initializer, 81-byte top-down terminal renderer and 34-byte game loop added.
- [x] Game-loop harness now covers poisoned-RAM startup, invalid-input retry, a legal Qb7# mate sequence, board display and terminal `#`.
- [ ] Full Z80Ex workflow pass for all modules and end-to-end tests; the latest run at [#52059801835](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52059801835) is queued after correcting assembler compatibility and the renderer's exact-byte assertion.
- [ ] Execute the assembled program on an actual ZX Spectrum-compatible emulator or hardware.
- [ ] Add pawn double push, promotion, en passant, castling and distinct checkmate/stalemate reporting.
- [ ] Improve black move choice beyond the first legal candidate.
- [ ] Produce a repeatable multi-ply transcript and package a single runnable image with documented ROM services.
- [ ] Reduce the complete runnable image toward 100 bytes.
- [ ] Obtain Guinness title-specific byte-counting guidelines.
## Engineering note
The 100-byte target is far below the 268/269-byte ChesSkelet public claim and the 288-byte LeanChess COM. The first realistic milestone is to reproduce one published baseline under a pinned toolchain. Any claim of progress below it must then be measured against identical input/output and rule requirements.
