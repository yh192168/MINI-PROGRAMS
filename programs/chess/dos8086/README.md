# Chess — DOS 8086 COM size-minimization track

Status: active DOS COM / 8086 assembly research. A 35-byte knight pseudo-legal generator candidate is awaiting NASM + independent emulator CI verification. No complete DOS human-vs-computer chess game has been built in this directory.

## Primary binary target

The primary target is a flat 16-bit DOS COM executable, assembled directly by NASM. A COM image contains only its loaded machine-code/data image: no ELF headers, program headers, dynamic loader metadata, C runtime startup, linker-generated sections, or library dependencies.

Runtime target:

- CPU: Intel 8086-compatible real mode.
- File format: DOS COM, raw flat binary, loaded at offset 0100h.
- Toolchain: NASM -f bin; no C compiler, linker, runtime library, or package manager is needed to assemble the candidate.
- I/O for the eventual full game: DOS character input/output interrupts; plain ASCII board only.
- No GUI or graphics.

DOS and its interrupt services are external runtime dependencies. Their bytes are not part of the COM image, but this must always be disclosed. A DOS COM image is not directly comparable to a standalone BIOS boot image unless runtime contracts are described.

## Two independent size profiles

### A. Complete playable terminal game

A candidate may claim this profile only when the COM program starts independently, accepts repeated human moves, updates and displays a board, validates moves, generates computer replies, and passes the tests for every rule it claims. Any omitted rule must be listed.

### B. 100-byte component target

The 100-byte aspiration is currently tracked as a component target. Every routine must state its exact caller preconditions, board layout, register inputs/outputs, and missing chess rules. A component is not a complete playable chess game and is not presented as one.

## Current component candidate

| Candidate | Bytes | Scope | State |
|---|---:|---|---|
| 8086 knight destination generator | 35 B | Caller-supplied 0x88 board; one knight; pseudo-legal destinations only | NASM CI pending |

The candidate uses a 128-byte 0x88 mailbox board at DS:1000h. The board is normalized relative to the moving side: 0=empty, 1=friendly piece, 2=enemy piece. BP contains the source square. DI points to an output buffer of at least eight words. DS=ES and DF=0 are required. Returned destinations are 16-bit 0x88 square indices; DI advances by two bytes per result, so the count is the DI increase divided by two.

The routine checks board boundaries and excludes friendly-occupied destination squares. It does not verify the source piece, king safety, check, pins, or any non-knight movement. It is a callable code component, not a standalone COM game.

Build and test:

```sh
sh programs/chess/dos8086/build-knight.sh
```

The script assembles default and -Ox NASM variants, requires byte-identical output, checks the complete component byte count, and invokes an independent 8086 emulator test against a separate move oracle.

## Prior-art reference points

These published examples are comparison points only; their source code is not copied into this project:

- Super Micro Chess describes DOS executables of 455 bytes for a simplified version and 583 bytes for a full-FIDE-rules version: https://smmax.sourceforge.net/
- Toledo Atomchess describes a 352-byte COM edition with restricted rules and a 779-byte reloaded edition with full chess movements: https://github.com/nanochess/Toledo-Atomchess

These are external reference points, not certified Guinness records. Their feature sets and runtime assumptions differ.

## Measurement and verification

For every candidate:

1. Assemble NASM default and -Ox variants.
2. Require byte-identical output.
3. Report exact file bytes, SHA-256, NASM version, and build command.
4. Test the exact binary in an independent 8086 emulator.
5. Compare results against an independently written rules oracle.
6. For the complete game, test multi-turn human/computer play, malformed input, illegal moves, captures, check evasion, and every rule claimed.
7. Retain readable reference code and a chronological optimization log.

A successful assembly is not proof of correctness. A byte count is not a record. Guinness application, title approval, evidence review, and certification are separate stages.
