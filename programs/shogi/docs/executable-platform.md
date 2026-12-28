# Executable platform selection for minimum-size Shogi

## Primary target: DOS COM, 8086 assembly

The primary minimum-size target is a DOS COM image assembled by NASM:

```sh
nasm -f bin source.asm -o game.com
```

NASM's flat-binary output writes the instruction/data bytes directly. The COM loader places the image at offset 0100h in the PSP segment. The file does not need an MZ executable header, an ELF header, section tables, relocations, a dynamic loader, a C runtime, or a general-purpose linker. This removes fixed executable-format and runtime overhead before any game logic is counted.

The program can call DOS services directly for keyboard and console I/O. Those services are external runtime dependencies and must be disclosed; they are not bytes inside the COM image. A self-contained machine-code file is not the same thing as a program that requires no operating system.

The 8086 is the baseline CPU because it provides a precisely documented minimum instruction set and runs in the original real-mode DOS environment. NASM is used because it emits flat COM bytes directly and permits explicit control over each instruction and addressing mode.

## CPU variants

An 80186-compatible candidate may be smaller than a strict 8086 candidate because the 80186 adds instructions such as PUSHA/POPA, immediate PUSH, and immediate forms of selected arithmetic instructions. These instructions only help when they replace a longer sequence in the actual game. They are not assumed to reduce size.

Every 80186 candidate must be labeled as 80186+ and tested on an 80186-compatible emulator. It must not replace an 8086 candidate in the same compatibility category. The accepted byte count is the actual assembled file, not a source-level estimate.

## Other flat-binary challengers

- **Z80 CP/M COM:** CP/M also loads transient programs at 0100h, but the CPU, calling convention, and BDOS interface differ. It is a distinct platform profile. It can be considered as a challenger only after the same game behavior is independently implemented and tested.
- **6502 bare-metal:** The instruction set can produce compact code for some operations, but a loader, memory map, keyboard/console interface, and startup contract must be included in the comparison. It is not an automatic size win.
- **BIOS boot sector:** The 512-byte sector size is a disk-format limit, not an executable-size advantage. A bootable image and its startup/runtime contract are different from a DOS COM application.
- **Linux ELF:** It offers a convenient host environment and has already produced the 4,144-byte Shogi terminal candidate, but the ELF container and system-call ABI make it a secondary comparison for this DOS-oriented work.

No platform is declared globally smallest by intuition. Compare actual tested bytes under the same declared behavior contract.

## Measurement and acceptance

For each release candidate, record:

1. CPU requirement (8086, 80186+, or another named processor).
2. Binary format and exact byte length of the runnable file.
3. Assembler/compiler version and full command line.
4. Runtime assumptions and external OS services.
5. Input/output protocol and all omitted game rules.
6. SHA-256 of the exact measured file.
7. Independent test result from the exact binary.

For DOS COM, count the complete standalone `.COM` file with `wc -c`. Do not count the assembler source, build script, emulator, reference engine, or test instrumentation. A move selector, pseudo-legal move generator, reduced-rule game, and full-rule game are separate measurement classes.

## Current scope boundary

Othello's 190-byte v46 DOS COM is a complete human-versus-CPU game under its documented deterministic policy, including flips, passes, end detection, and result output.

Shogi's current minimum DOS COM interaction candidate is **406 B (v22)**. It validates pseudo-legal piece movement and sliding rays, has text-only input/output, and passes the independent DOS interaction suite. The optimization series also measured 439 B (v13), 436 B (v14), 435 B (v15), 429 B (v16/v17), 425 B (v18), 415 B (v19), 411 B (v20/v21), and 406 B (v22). The 145-byte and 209-byte candidates are move generators, not games; the older 288–307-byte interaction profiles omit movement-geometry validation, and the 583-byte variant adds a 9×9 ASCII board to the v3 ruleset. All DOS game variants discard captures instead of adding them to hands and omit promotion, drops, nifu, dead-rank restrictions, king safety, pawn-drop mate, checkmate, and repetition. The 4,144-byte Linux ELF remains a separate, broader-rule standard-start human-vs-computer profile; the two size classes are not equivalent.

These categories must remain separate in all size tables and any record proposal.
