# Chess — DOS 8086 COM size-minimization track

Status: design and measurement plan. No DOS Chess candidate has been measured or verified in this directory yet.

## Primary binary target

The primary target is a flat 16-bit DOS COM executable, assembled directly by NASM. This is preferred over the current Linux ELF candidate because the COM file contains only its loaded machine-code/data image: no ELF headers, program headers, dynamic loader metadata, C runtime startup, linker-generated sections, or library dependencies.

Runtime contract:

- CPU: Intel 8086-compatible real mode.
- File format: DOS COM, raw flat binary, loaded at offset 0100h.
- Toolchain: NASM -f bin; no C compiler, linker, runtime library, or package manager is part of the executable.
- I/O: DOS character input/output interrupts; no GUI and no graphics.
- Board: plain ASCII text.
- Human input: compact coordinate moves.
- Computer: must return a move that is legal under the profile's declared rules.

The DOS environment and interrupt services are external runtime dependencies. Their bytes are not part of the COM image, but this dependency must always be stated. We will not compare a DOS COM image directly with a standalone BIOS boot image as though the runtime contracts were identical.

## Two independent size profiles

### A. Complete playable terminal game

This must start as a standalone COM program, accept repeated human turns, update and display the board, validate human moves, and make computer replies. Its rule profile must be explicit. Any omitted rule (for example castling, en passant, promotion choice, repetition, or draw adjudication) must be listed.

### B. 100-byte research target

This is an aspirational component-level target. It may be a move selector or a narrowly scoped move-generation routine, but it must state every caller precondition, input memory layout, register value, and omitted rule. It must not be described as a complete playable game unless it independently satisfies profile A.

Both profiles count the complete file bytes. Inline fragments, preloaded-register payloads, fall-through blobs, and code that relies on uncounted caller setup receive separate labels and are never advertised as standalone COM programs.

## Prior-art reference points

These published examples are comparison points only; their source code is not copied into this project:

- Super Micro Chess describes DOS executables of 455 bytes for a simplified version and 583 bytes for a full-FIDE-rules version: https://smmax.sourceforge.net/
- Toledo Atomchess describes a 352-byte COM edition with restricted rules and a 779-byte reloaded edition with full chess movements: https://github.com/nanochess/Toledo-Atomchess

These figures show why 100 bytes is an unusually aggressive target for an actual chess-playing program. They do not establish a Guinness title or a current official record.

## Measurement and verification

For every candidate:

1. Assemble both NASM default and -Ox variants.
2. Require byte-identical output when comparing optimization modes.
3. Report wc -c, SHA-256, NASM version, and exact assembler command.
4. Test the exact binary in an independent 8086 emulator.
5. Compare generated moves against an independently written rules oracle.
6. For the complete game, test multi-turn human/computer sessions, malformed input, illegal moves, captures, check evasion, and every rule claimed by that profile.
7. Retain readable reference code and a chronological optimization log.

A successful assembly is not proof of correctness. A size is not a record. Guinness application, title approval, evidence review, and certification are separate stages.

## Build entry points

The NASM scripts and tests will be added here as candidates become available. Until a candidate and its test harness exist, no byte count is claimed.
