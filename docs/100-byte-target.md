# 100-byte target: platform and binary-format decision

## Decision

The primary size-code target is:

- **Runtime:** MS-DOS, real mode
- **Executable format:** DOS COM flat binary, loaded at offset 0100h
- **CPU:** 80186-compatible x86 as the size-optimized target; keep a strict 8086-compatible build as a comparison
- **Implementation language:** x86 assembly
- **Assembler:** NASM, using its raw-binary output mode so no object-file or linker wrapper is added
- **Metric:** exact byte length of the emitted COM file; report runtime RAM separately

The 80186-compatible path is allowed because the objective is minimum executable size, not compatibility with the original 8086. The strict 8086 version remains useful as a compatibility baseline. No C runtime, standard library, ELF header, PE header, or general-purpose linker is part of the selected runtime.

## Why this is the best first target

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
| CP/M or ZX Spectrum, Z80 assembly | Secondary experiment only | An 8-bit ISA may have compact encodings, but there is no verified Shogi-size advantage yet; ZX81 chess examples are still hundreds of bytes |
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
3. Stop generating all 30 moves when the interface only needs one candidate; measure the additional cost of selecting and emitting that move.
4. Reuse state initialization, board sentinels, direction tables, loop counters, and output storage only where the emulator proves the behavior equivalent.
5. Evaluate Z80 or 6502 only after a directly comparable executable and emulator test exist.

Every candidate is tested before its byte count is accepted. The test binary may contain a generalized test mode; its size is reported separately from the optimized candidate.

## Reference sources

- Guinness World Records, “Smallest chess computer program”: https://www.guinnessworldrecords.com/world-records/598436-smallest-chess-computer-programme
- LeanChess, DOS COM sizes and 80186 optimization notes: https://leanchess.github.io/
- Super Micro Chess Engine, DOS assembly sizes and rule scopes: https://smmax.sourceforge.net/
- NASM full-program examples, DOS COM and Linux ELF size baselines: https://github.com/pts/pts-nasm-fullprog
