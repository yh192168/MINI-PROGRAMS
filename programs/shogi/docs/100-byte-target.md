# Shogi DOS COM move-selector size track: entry-point and preloaded-payload measurements

## Current objective

The original milestone was **100 bytes for a flat DOS COM entry-point component that returns one Black move candidate from a caller-supplied Shogi mailbox board**. The smallest verified self-initializing entry-point profile is now **74 bytes under an explicit DF=0 entry precondition**; the **75-byte profile remains the DF-independent entry variant** because it executes `CLD`. The smallest verified DOS 8086 full-board scanning register-preloaded COM payload remains **61 bytes** and uses a narrower, caller-preloaded occupancy ABI. The 74-byte and 61-byte results have different caller contracts and are not interchangeable. Smaller Z80, SM83 and Intel 8080 helpers exist, including a 9-byte Z80 scanner that receives precomputed candidate addresses, but they belong to separate calling-contract categories. The smallest equivalent selected-source vector-list helpers are 20 bytes on Z80 and SM83; the Intel 8080 port measures 22 bytes. The [cross-architecture microcomponent matrix](microcomponent-size-matrix.md) records those separately. None of these components is a complete Shogi game: they do not read human input, print moves, implement full Shogi rules, or search strategically.

The 300-byte human-playable target has been suspended as the active optimization metric. Its prior work is preserved in [the 300-byte target record](300-byte-target.md), and the 288-byte interactive reduced-rule COM version remains a separate benchmark. The 3,900-byte Linux i386 overlapped-header terminal program is the smallest tested human-playable standard-start file; the 3,932-byte conventional ELF32 and 4,128-byte x86-64 alternatives remain available. Both are separately scoped terminal profiles rather than fully adjudicated tournament engines.

## Verified candidate status (updated 2026-12-30)

| Candidate | Measured size | Status | SHA-256 |
|---|---:|---|---|
| `shogi_first_move_xlat3.asm` | **61 B** | Verified; full-board scan, Knight class 0, occupancy-only opponent ABI; XLAT; 71 cases | `80c4de88eb525f3b42a8b8839b48759cb6fb6dcb6b7ade7b79d7542f6863dd65` |
| `shogi_first_move_xlat2.asm` | **63 B** | Verified preloaded ABI; XLAT; 7-byte mask table; 71 cases | `d5f83ecfdfef74cdbeb8675cfa652108b60e7dbf6d508f2acea1f4710ba3bbb2` |
| `shogi_first_move_xlat.asm` | 64 B | Verified preloaded ABI; XLAT; zero-entry mask table; 71 cases | `be4a98c3ac351b247e1f5acd98536886efa09c59916019fb603ba5f96ca06a14` |
| `shogi_first_move_preloaded.asm` | 68 B | Verified preloaded DI/CX/DF ABI; direct indexed table; 71 cases | `22a34e44ffb88c46555c0644e6ec03f9bd589a2d27de9a2d5e2a1503e14876b5` |
| `shogi_first_move_compact.asm` | **75 B** | Verified self-initializing entry-point profile; compact Pawn/Lance class input; 71 cases | `6e2554b825d6e2eeac6a7d7dd2de886827b54f82a0cca8b55fc7f38d9c57315e` |
| `shogi_first_move_compact_df0.asm` | **74 B** | Verified entry-point profile; requires DF=0 on entry; all 71 cases passed | `69d9eac1882a7c19d49e708b4b8b7d42fc0da75ea091bedd7a0178edd8f0b88f` |
| `shogi_first_move_8mask_v2.asm` | **76 B** | Verified; AL-side compare, 8-bit masks plus Knight mask; DI/BX/CF; 71 cases | `a98d1210ec2bcc0381a9c4d763d5e8e949a4a41d997c9153d3eecc40d509b020` |
| `shogi_first_move_8mask.asm` | 77 B | Verified; 8-bit regular masks plus separate Knight mask; DI/BX/CF; 71 cases | `043c1062e6c169c26962f110bd0c486758c3edd10e98f296af68b9e8353c081c` |
| `shogi_first_move_di.asm` | 79 B | Verified; DI/BX/CF result ABI; 71 oracle cases | `71ebf94b484ab62dfc0accaba61c46116c86a6b21a057678bf1aa2f2455c1c6b` |
| `shogi_first_move_di.asm` (before memory TEST) | 80 B | Verified; DI/BX/CF result ABI; 71 oracle cases | `804651fc0a7db154590bcde186a80a270cf0721748f8815e7a0f49bb7acc9381` |
| `shogi_first_move_mask.asm` | 81 B | Verified; bitmask table, BP/BX/CF ABI; 71 oracle cases | `5c9bf7d5eedaa75e0fdb8eeafc66ee7f98fcfddf10239a1adae613bad24fc9eb` |
| Earlier bitmask version | 84 B | Verified; superseded by unconditional-LODSB loop | `16d60735483c76505ab61e11515f835a08822b29fa3792cf3f76e234c5422932` |
| `shogi_first_move_90.asm` | 91 B | Verified; BP/BX/CF register-return ABI | `1a41730230e8d468202c95e955e46534345e082f3c0d59979b88af8f129b984f` |
| `shogi_first_move_100.asm` | 96 B | Verified; packed source/destination return in AX | `a2d93d9c7171da380d9381d1d81227da54d27e2c36729586aa192ea0b79f64` |
| Existing RAM-input generator | 145 B | Verified; emits all pseudo-legal board moves | `31b9f209f283902b1a9597abb49308ad6d9f20c1d6bf4b76a902587c85461fc8` |

GitHub Actions [run 52665408568](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52665408568) verified the 61-byte occupancy-only XLAT payload with NASM 3.01. Ordinary and `-Ox` binaries were both 61 B and byte-identical. Both exact binaries passed all 71 independent oracle cases. SHA-256: `80c4de88eb525f3b42a8b8839b48759cb6fb6dcb6b7ade7b79d7542f6863dd65`.

The 63-byte predecessor retains separate White-piece classes and an empty-square marker. Its verification remains recorded in [run 52663894986](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52663894986), SHA-256 `d5f83ecfdfef74cdbeb8675cfa652108b60e7dbf6d508f2acea1f4710ba3bbb2`.

The **75-byte entry-point profile** remains the smallest self-initializing COM candidate in this series. It uses the compact piece classes Pawn/Lance=1, Knight=2, Silver=3, Gold=4, Bishop=5, Rook=6, King=7; the caller supplies this encoded board at the fixed mailbox address. Its ordinary and `-Ox` images both passed 71 cases in [run 52661080703](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52661080703), SHA-256 `6e2554b825d6e2eeac6a7d7dd2de886827b54f82a0cca8b55fc7f38d9c57315e`.

The **74-byte DF=0 entry-point profile** is a one-byte-shorter derivative of the 75-byte source. Its only code change is removal of `CLD`; therefore it has a strict **DF=0 on entry** precondition. NASM 3.01 assembled 74 bytes, and `-Ox` produced an identical image. The 75-byte control passed with DF=1, while the 74-byte variant passed with DF=0; both passed 71 independent oracle cases in [run 52688770796](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52688770796). SHA-256: `69d9eac1882a7c19d49e708b4b8b7d42fc0da75ea091bedd7a0178edd8f0b88f`. Do not use the 74-byte result where the entry DF is unknown; the 75-byte version is the compatible fallback.

The **61-byte register-preloaded COM payload** omits register/table-address setup and additionally uses an occupancy-only board ABI. Caller preconditions: DS addresses the board and code tables; BX=`piece_masks` (base of the seven-byte mask table); BP=direction-table base; DI=mailbox start; CX=130; DF=0. Black classes are Knight=0, Pawn/Lance=1, Silver=2, Gold=3, Bishop=4, Rook=5, King=6. Empty squares and every White piece are collapsed to `80h`; sentinel cells are `FFh`. On success it returns DI=target, BX=source, CF=0; on no move it returns CF=1. This ABI intentionally discards White-piece identity and does not distinguish a capture from an empty destination; that information is not needed by this one-step candidate selector. It is separate from the 75-byte entry-point and 63-byte preloaded COM profiles.

The 95-byte source uses a 10×13 mailbox and checks one-step directions for the eight unpromoted piece kinds. A leading guard byte permits 8-bit signed address offsets while retaining edge safety. The regression tests compare the returned move to a separately written Python move oracle across the standard starting position, piece-specific positions, empty/White-only boards and deterministic random positions.

The 95-byte no-`CLD` entry-point build was **not accepted**: the emulator test deliberately starts with EFLAGS=0x400, which sets DF=1. Because that candidate used `LODSB` without clearing DF or declaring a DF=0 caller precondition, it read the direction table backwards and produced an invalid move. The accepted 75-byte entry-point profile executes `CLD`. The later 68/64/63/61-byte payloads are register-preloaded DOS COM-format images with a DF=0 precondition. Their tests initialize EFLAGS=0; each runs from a preloaded entry state and RET exits through the DOS termination stub rather than returning to an arbitrary application.

## Related smaller selected-source payloads

The Z80 20-byte zero-empty and 21-byte predecessor subroutines, Intel 8080 22-byte subroutine, 8086 45-byte piece-aware single-source COM payload, and 8086 27-byte generic direction-mask COM payload are smaller but do not scan the board for a source piece. Their input contracts and exact byte accounting are in the [cross-architecture microcomponent matrix](microcomponent-size-matrix.md). They must not be described as smaller full-board selectors or playable Shogi programs.

## Component contract

- File format: flat DOS COM binary; NASM 3.01; strict 8086 instruction set for the current baseline.
- Input: caller-supplied 10×13 mailbox at segment offset 1001h, with a leading 00h guard at 1000h.
- Board encoding is candidate-specific. The 75-byte entry-point and 63-byte preloaded COM profiles use compact Pawn/Lance and piece classes; the 61-byte preloaded COM profile uses Knight=00h, Black classes 01h–06h, 80h for empty or any White piece, and FFh for sentinels. Older 91/96-byte candidates use the original eight piece codes.
- Side: Black only.
- Move result: candidate-specific ABI. The 75-byte entry-point profile returns source in DI, target in BX and status in CF. The 61-byte register-preloaded COM payload returns target in DI, source in BX and status in CF.
- Direction flag: the 75-byte entry-point profile executes `CLD`; the 68/64/63/61-byte preloaded COM payloads require the caller to enter with DF=0 and do not clear it. Their tests preload DF=0. The rejected 95-byte experiment omitted `CLD` while assuming DF=0, and failed when entered with DF=1.
- Movement scope: the current experiment checks one step for every direction, including sliders; it does not trace slider rays.
- Excluded: board setup, input/output, turn management, captures-to-hand, promotion, drops, king safety, check/checkmate and repetition.

This is a **move-selector component**, not a playable Shogi program or a legal-move generator for complete standard Shogi. A smaller component is not accepted just because it assembles under 100 bytes. The exact measured binary must pass the same independent oracle suite as the unoptimized reference contract.

## Preloaded 63-byte COM-payload ABI

The 63-byte image is a register-preloaded DOS COM-format payload, not a self-initializing COM entry point or a normal function-call subroutine. Its entry contract is deliberately explicit:

- CPU: strict 8086; assembler: NASM 3.01; flat `-f bin` output with `org 0x100`.
- DS must address both the mailbox and the image's lookup tables.
- BX must equal `piece_masks-1`, i.e. one byte before the first entry of the seven-byte table. Valid piece classes 1..7 index the table at BX+AL. Class zero is never looked up.
- BP must point to the ten-byte direction table.
- DI points to the first byte of a caller-supplied 10×13 mailbox; CX=130; DF=0.
- Input classes: Pawn/Lance=1, Knight=2, Silver=3, Gold=4, Bishop=5, Rook=6, King=7; 00h sentinel, 80h empty, 81h..87h White.
- Success: DI=target address, BX=source address, CF=0. No candidate: CF=1.
- The routine uses AX, DX and SI as scratch. It does not initialize the board, set DS, set BX/BP/DI/CX, or clear DF. Caller setup is excluded from the 63-byte payload measurement and must be reported separately.

The 64-byte predecessor retained a dummy zero mask at table index zero and used a sign-only source skip. The 63-byte version uses `JLE` to skip zero sentinel and negative empty/White cells, allowing the dummy byte to be removed. Both images are independently tested against the same 71 cases.

## Preloaded 61-byte occupancy-only COM-payload ABI

The 61-byte image is a register-preloaded DOS COM-format payload, not a self-initializing COM entry point or a normal function-call subroutine. Its input contract is narrower than the 63-byte profile because it collapses all opponent pieces and empty squares into one occupancy value:

- CPU: strict 8086; assembler: NASM 3.01; flat `-f bin` output with `org 0x100`.
- DS addresses the mailbox and both lookup tables.
- BX points directly to the seven-byte piece mask table; BP points to the ten-byte direction table.
- DI points to the first byte of the 10×13 mailbox; CX=130; DF=0.
- Black piece classes: Knight=0, Pawn/Lance=1, Silver=2, Gold=3, Bishop=4, Rook=5, King=6.
- Empty squares and all White pieces are encoded as `80h`; sentinel cells are `FFh`. The extra leading guard byte may be `00h`; it is never a playable square.
- Success: DI=target address, BX=source address, CF=0. No candidate: CF=1.
- The routine uses AX, DX and SI as scratch. It does not initialize the board, set DS, set BX/BP/DI/CX, or clear DF. Caller setup is excluded from the 61-byte payload size.

The Knight uses class zero. The source scan's `OR AL,AL` sets ZF for that class; `CBW`, `XLAT`, and `XCHG` preserve the flags, so the later `JNZ` selects the Knight's two high direction bits without an extra compare. The target check uses exact equality with `80h`, rather than a sign-bit test, so `FFh` sentinels and Black-owned squares are rejected. The 71-case oracle is evaluated on the original, richer board, while the emulator receives the compact occupancy-only encoding.

## Measurement rules

Every accepted entry must record: byte count, SHA-256, NASM version and command, supported CPU, memory layout, caller responsibilities, return ABI, test command, tested cases and CI run. Ordinary and `-Ox` outputs must be compared. No helper code or external service may perform any of the component's measured logic. Board storage supplied by the caller is reported separately from the binary size.

---


---

# Historical 100-byte experiment target

This document records an earlier component-size experiment. The active project
target was revised on 2026-12-27 to **300 bytes for a single runnable,
human-playable Shogi executable**. See [the active 300-byte target](300-byte-target.md).

The previous 100-byte objective referred to a narrow pseudo-legal move
generator, not a complete Shogi game. Its smallest verified RAM-input DOS COM
candidate is 145 bytes and requires a caller-supplied mailbox board. The
standard-start 209-byte COM candidate initializes the starting board and emits
pseudo-legal moves, but it still does not accept human moves or play a complete
game.

Those historical measurements remain useful for component experiments. They
must not be represented as playable Shogi programs or compared with the
human-playable 5,232-byte Linux terminal executable as equivalent behavior.

The older detailed experiment notes and measurement hashes remain below for
historical reproducibility.

---

## Decision

There is not yet enough Shogi-specific evidence to declare one instruction set the global winner. The work therefore uses two directly comparable tracks:

- **Verified baseline:** MS-DOS, real mode, DOS COM flat binary, 80186-compatible x86 assembly, NASM raw-binary output. Keep a strict 8086-compatible build as a comparator.
- **Measured challenger:** a strict-base-Z80 single-source selector is verified at 21 bytes including 10 bytes of per-piece direction data. It is not a comparable full-board scanner: the caller selects a source piece and supplies its vector list. A full-board Z80 selector remains unmeasured.
- **Metric:** exact byte length of the runnable binary; report runtime RAM, loader assumptions, and external services separately.

The 80186-compatible path is allowed because the objective is minimum executable size, not compatibility with the original 8086. The strict 8086 version remains useful as a compatibility baseline. No C runtime, standard library, ELF header, PE header, or general-purpose linker is part of the selected runtime.

## Why DOS COM is the best starting baseline

A DOS COM program is already a flat code/data image. A documented NASM-oriented DOS COM runtime can produce a one-byte program that simply returns to DOS; the same reference gives 31 bytes for a minimal DOS EXE and 91 bytes for a minimal Linux i386 ELF without header-overlap tricks. These are empty-program format baselines, not Shogi-engine measurements, but they show why COM is attractive for a 100-byte objective.

Prior compact chess work supports the same choice:

- LeanChess documents a **288-byte DOS COM** barebone chess program for IBM PC AT-compatible machines. It also records that 80186's one-byte PUSHA/POPA instructions helped reduce register-save code.
- Guinness World Records lists a **354-byte** smallest chess computer program, achieved on 23 September 2022.
- Super Micro Chess Engine reports **455 bytes** for a simplified DOS assembly build and **583 bytes** for its full-FIDE-rule build.

These are chess projects, not Shogi equivalents. Their file sizes cannot be used to predict an exact Shogi result. They do show that a working chess-playing program already needs several hundred bytes, even with substantial simplifications.

## Alternatives considered

| Candidate | Decision | Reason |
|---|---|---|
| DOS COM, x86 assembly, NASM | **Primary** | Flat executable, almost no loader/runtime overhead, prior 288-byte DOS chess example, and an existing independently tested Shogi assembly baseline |
| DOS COM, strict 8086 | Retain as comparator | Better compatibility, but excludes 80186 instructions that can shorten code |
| Z80 raw binary, bare-metal/declared loader | **21-byte single-source helper measured** | `DJNZ` preserves flags and compresses the counted vector loop; the measured routine still excludes source selection and platform loader |
| 6502 bare-metal | Not selected initially | Potentially compact instruction encoding, but the runtime, loader, and input/output contract would need a new independent harness |
| C, Linux ELF, or macOS Mach-O | Not the 100-byte target | The executable/runtime format and system interface add a substantial fixed cost before Shogi logic is included |

An 8-bit CPU is not automatically smaller. The complete instruction sequence, memory layout, loader contract, and I/O interface matter more than the register width alone.

## Important distinction: 100 bytes versus a playable Shogi program

The 100-byte figure is an **experimental target**, not a claim that a complete legal Shogi opponent can fit in 100 bytes.

The current 209-byte DOS COM baseline is only a move-generation prototype. It initializes the standard starting position, assumes Black to move, and writes 30 pseudo-legal board-move pairs to a fixed RAM address. It does **not** accept human moves, choose one move, handle drops or promotions, filter self-check, or play a game. Its output is not a legal-move guarantee.

We will keep three scopes separate:

1. **Tiny code experiment:** fixed position and a narrowly defined operation. This is where the 100-byte target is pursued.
2. **Weak playable Shogi opponent:** no search or strategic evaluation, but it must accept a position and return a legal Shogi move. It still needs the relevant Shogi rules; weak strength does not remove rule-handling code.
3. **Full-rules engine:** the separate C reference implementation, including game history and adjudication work.

A smaller result is accepted only when its exact input, output, CPU, RAM assumptions, and supported rules are stated. A pseudo-legal move generator must never be described as a complete Shogi-playing program.

## First optimization experiments

1. Keep the existing strict 8086 candidate as the verified baseline.
2. Build an 80186-compatible variant and test whether PUSHA/POPA or other instructions reduce the emitted byte count.
3. Extend the tested Z80 single-source routine into a board-scanning profile, then measure caller/setup code and board initialization as well as the raw code/data image.
4. Stop generating all 30 moves when the interface only needs one candidate; measure the additional cost of selecting and emitting that move.
5. Reuse state initialization, board sentinels, direction tables, loop counters, and output storage only where the emulator proves the behavior equivalent.
6. Compare x86 and Z80 only when caller contract, board representation, source selection, move rules, included data and loader costs are equivalent.

Every candidate is tested before its byte count is accepted. The test binary may contain a generalized test mode; its size is reported separately from the optimized candidate.

## Reference sources

- Guinness World Records, “Smallest chess computer program”: https://www.guinnessworldrecords.com/world-records/598436-smallest-chess-computer-programme
- LeanChess, DOS COM sizes and 80186 optimization notes: https://leanchess.github.io/
- Super Micro Chess Engine, DOS assembly sizes and rule scopes: https://smmax.sourceforge.net/
- NASM full-program examples, DOS COM and Linux ELF size baselines: https://github.com/pts/pts-nasm-fullprog


## Measured RAM-input candidate (2026-12-25)

The first meaningful size reduction is a separate generalized-input candidate, not a replacement for the standard-start baseline:

| Candidate | Binary | Contract | Result |
|---|---:|---|---:|
| Standard-start 8086 COM | `dos8086/shogi_movegen.asm` | Initializes the initial position and enumerates Black's pseudo-legal board moves | 209 bytes |
| RAM-input 8086 COM (historical toolchain) | `dos8086/shogi_ram_movegen.asm` | Reads a caller-supplied 10x13 mailbox board and side-to-move; emits all pseudo-legal board moves | 152 bytes |

The historical 152-byte RAM-input build was 57 bytes (27.3%) smaller because it removes initial-position construction and receives state from its caller. NASM 3.01 later assembles the same source into 145 bytes. Its memory contract is board `0x1000..0x1081`, side byte `0x1090`, output buffer `0x1200` (zero-pair terminated). It passed the same 69 independent board cases used by the generalized test harness. The result is not directly interchangeable with the 209-byte file: one expects external state, the other builds the standard initial state itself.

Neither program is a complete playable Shogi engine. Both generate pseudo-legal board moves only; drops, promotion selection, king-safety filtering, uchifuzume, and game adjudication remain outside this prototype.


## 145-byte RAM-input COM with NASM 3.01 (GitHub Actions run #51773628728)

The same RAM-input assembly source that had previously measured 152 bytes was reassembled with NASM 3.01. The new assembler output is **145 bytes**, with no source-code change. The independent Unicorn test suite still passes all 69 generalized board cases; the standard-start candidate still generates 30 pseudo-legal moves.

| Candidate | NASM 3.01 size | SHA-256 |
|---|---:|---|
| Standard-start DOS COM | 209 bytes | `441da293fb498345ef9f8c63eebc36c2dd240b965a30e9582f63fe66ea9796c5` |
| RAM-input DOS COM | **145 bytes** | `31b9f209f283902b1a9597abb49308ad6d9f20c1d6bf4b76a902587c85461fc8` |

The `-Ox` output is byte-identical for both candidates in this toolchain. The workflow installs the exact NASM package version and verifies the byte counts, then executes the same independent emulator oracle. This is an assembler/toolchain-specific measured result; the earlier 152-byte build remains in the historical log and must not be silently overwritten.

Both binaries remain pseudo-legal board-move generators, not playable Shogi engines. The 100-byte milestone was subsequently reached by the compact selector; this historical 145-byte move-generator candidate remains a separate pseudo-legal component and is not a Guinness-approved record.


## Verified 74-byte DOS COM variant with DF=0 precondition (2026-12-30)

The 74-byte candidate is a derivative of the verified 75-byte compact entry-point selector. Its only source change is removal of the one-byte `CLD` instruction.

- Source: [`dos8086/shogi_first_move_compact_df0.asm`](../dos8086/shogi_first_move_compact_df0.asm)
- Test: [`tests/shogi_first_move_compact_df0_test.py`](../tests/shogi_first_move_compact_df0_test.py)
- Exact size: **74 B**; the `-Ox` build is byte-identical.
- CPU/toolchain: 8086, NASM 3.01, flat DOS COM.
- Board and return ABI: unchanged from the 75-byte compact selector.
- Entry precondition: **DF=0**.
- Verification: the 75-byte control passed 71 cases with DF=1; the 74-byte candidate passed 71 independent oracle cases with DF=0.
- CI: [run 52688770796](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52688770796).
- SHA-256: `69d9eac1882a7c19d49e708b4b8b7d42fc0da75ea091bedd7a0178edd8f0b88f`.

The saving is exactly the removal of `CLD`, not a reduction in movement logic. If DF=1, `LODSB` traverses the direction table backwards, so this is not a DF-independent executable. The 75-byte profile remains the safer variant when the entry direction flag is unspecified. Both are one-step pseudo-legal selectors, not playable Shogi programs.
