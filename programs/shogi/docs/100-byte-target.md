# Shogi DOS COM move-selector size track: 100-byte milestone and sub-75-byte target

## Current objective

The original milestone was **100 bytes for a flat DOS COM component that returns one Black move candidate from a caller-supplied Shogi mailbox board**. That milestone has been exceeded. The current best verified component is **75 bytes** under a compact piece-class input ABI; the next target is **74 bytes or smaller**. The component is not a complete Shogi game: it does not initialize the board, read human input, print a move, or implement the full rules. The caller supplies the board and interprets the result. The exact CPU, board encoding, guard bytes and register-return contract are part of the measurement.

The 300-byte human-playable target has been suspended as the active optimization metric. Its prior work is preserved in [the 300-byte target record](300-byte-target.md), and the 288-byte interactive reduced-rule COM version remains a separate benchmark. The 4,656-byte Linux terminal program remains the most useful standard-rule-oriented human-playable baseline.

## Verified candidate status (updated 2026-12-30)

| Candidate | Measured size | Status | SHA-256 |
|---|---:|---|---|
| `shogi_first_move_compact.asm` | **75 B** | Verified; compact Pawn/Lance class input; DI/BX/CF; 71 cases | `6e2554b825d6e2eeac6a7d7dd2de886827b54f82a0cca8b55fc7f38d9c57315e` |
| `shogi_first_move_8mask_v2.asm` | **76 B** | Verified; AL-side compare, 8-bit masks plus Knight mask; DI/BX/CF; 71 cases | `a98d1210ec2bcc0381a9c4d763d5e8e949a4a41d997c9153d3eecc40d509b020` |
| `shogi_first_move_8mask.asm` | 77 B | Verified; 8-bit regular masks plus separate Knight mask; DI/BX/CF; 71 cases | `043c1062e6c169c26962f110bd0c486758c3edd10e98f296af68b9e8353c081c` |
| `shogi_first_move_di.asm` | 79 B | Verified; DI/BX/CF result ABI; 71 oracle cases | `71ebf94b484ab62dfc0accaba61c46116c86a6b21a057678bf1aa2f2455c1c6b` |
| `shogi_first_move_di.asm` (before memory TEST) | 80 B | Verified; DI/BX/CF result ABI; 71 oracle cases | `804651fc0a7db154590bcde186a80a270cf0721748f8815e7a0f49bb7acc9381` |
| `shogi_first_move_mask.asm` | 81 B | Verified; bitmask table, BP/BX/CF ABI; 71 oracle cases | `5c9bf7d5eedaa75e0fdb8eeafc66ee7f98fcfddf10239a1adae613bad24fc9eb` |
| Earlier bitmask version | 84 B | Verified; superseded by unconditional-LODSB loop | `16d60735483c76505ab61e11515f835a08822b29fa3792cf3f76e234c5422932` |
| `shogi_first_move_90.asm` | 91 B | Verified; BP/BX/CF register-return ABI | `1a41730230e8d468202c95e955e46534345e082f3c0d59979b88af8f129b984f` |
| `shogi_first_move_100.asm` | 96 B | Verified; packed source/destination return in AX | `a2d93d9c7171da380d9381d1d81227da54d27e2c36729586aa192ea0b79f64` |
| Existing RAM-input generator | 145 B | Verified; emits all pseudo-legal board moves | `31b9f209f283902b1a9597abb49308ad6d9f20c1d6bf4b76a902587c85461fc8` |

GitHub Actions [run 52661080703](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52661080703) verified the 75-byte compact-class candidate with NASM 3.01. Ordinary and `-Ox` binaries were both 75 B and byte-identical. Each exact binary passed 71 independent oracle cases. SHA-256: `6e2554b825d6e2eeac6a7d7dd2de886827b54f82a0cca8b55fc7f38d9c57315e`. Its input ABI maps original Pawn and Lance codes to class 1, Knight to class 2, Silver to 3, Gold to 4, Bishop to 5, Rook to 6 and King to 7; the caller performs this encoding. This differs from the ordinary piece-code 76-byte candidate.

The 95-byte source uses a 10×13 mailbox and checks one-step directions for the eight unpromoted piece kinds. A leading guard byte permits 8-bit signed address offsets while retaining edge safety. The regression tests compare the returned move to a separately written Python move oracle across the standard starting position, piece-specific positions, empty/White-only boards and deterministic random positions.

The 95-byte no-`CLD` build was **not accepted**: the emulator test starts with EFLAGS=0x400, which sets DF=1. Because the candidate used `LODSB` without clearing DF, it read the direction table backwards and produced an invalid move. Both accepted candidates execute `CLD` before using string instructions. The CI result confirms that `-Ox` does not improve either candidate under NASM 3.01.

## Component contract

- File format: flat DOS COM binary; NASM 3.01; strict 8086 instruction set for the current baseline.
- Input: caller-supplied 10×13 mailbox at segment offset 1001h, with a leading 00h guard at 1000h.
- Board values: 00h sentinel, 80h empty, 01h–08h Black pieces, 81h–88h White pieces.
- Side: Black only.
- Move result: candidate-specific ABI. The 75-byte version returns the source in DI, destination in BX, and status in CF; earlier variants use BP/BX/CF or pack source/destination in AX.
- Direction flag: the component clears DF with `CLD` before `LODSB`; the test deliberately enters with DF=1.
- Movement scope: the current experiment checks one step for every direction, including sliders; it does not trace slider rays.
- Excluded: board setup, input/output, turn management, captures-to-hand, promotion, drops, king safety, check/checkmate and repetition.

This is a **move-selector component**, not a playable Shogi program or a legal-move generator for complete standard Shogi. A smaller component is not accepted just because it assembles under 100 bytes. The exact measured binary must pass the same independent oracle suite as the unoptimized reference contract.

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
- **Top challenger:** Z80 assembly in a flat-binary environment (CP/M or a clearly specified bare-metal loader). The same test contract must be implemented before byte counts are compared.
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
| Z80 flat binary, CP/M or bare-metal loader | **Top challenger** | An 8-bit ISA may yield denser code; LeanChess explicitly suggests an 8-bit port could be smaller, but no comparable Shogi measurement exists yet |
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
3. Port the same fixed-start move-generation contract to Z80 assembly and compare the actual binary size, not instruction-count intuition.
4. Stop generating all 30 moves when the interface only needs one candidate; measure the additional cost of selecting and emitting that move.
5. Reuse state initialization, board sentinels, direction tables, loop counters, and output storage only where the emulator proves the behavior equivalent.
6. Compare the best x86 and Z80 versions under identical input/output and rule assumptions before selecting the final platform.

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
