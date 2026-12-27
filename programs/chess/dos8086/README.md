# Chess — DOS 8086 COM size-minimization track

Status: active DOS COM / 8086 assembly research. Verified knight pseudo-legal generators currently measure 35 B (standard), 27 B (register-preloaded), 31 B (sentinel-border), 23 B (preloaded sentinel-border), and 22 B (inline fall-through), each passing 1,064 independent 8086-emulator cases. Shared knight/king kernels are now under CI. No complete DOS human-vs-computer chess game has been built in this directory.

## Primary binary target

The primary target is a flat 16-bit DOS COM executable, assembled directly by NASM. A COM image contains only its loaded machine-code/data image: no ELF headers, program headers, dynamic loader metadata, C runtime startup, linker-generated sections, or library dependencies.

Runtime target:

- CPU: Intel 8086-compatible real mode.
- File format: DOS COM, raw flat binary, loaded at offset 0100h.
- Toolchain: NASM -f bin; no C compiler, linker, runtime library, or package manager is needed to assemble the candidates.
- I/O for the eventual full game: DOS character input/output interrupts; plain ASCII board only.
- No GUI or graphics.

DOS and its interrupt services are external runtime dependencies. Their bytes are not part of the COM image, but this must always be disclosed. A DOS COM image is not directly comparable to a standalone BIOS boot image unless runtime contracts are described.

## Two independent size profiles

### A. Complete playable terminal game

A candidate may claim this profile only when the COM program starts independently, accepts repeated human moves, updates and displays a board, validates moves, generates computer replies, and passes the tests for every rule it claims. Any omitted rule must be listed.

### B. 100-byte component target

The 100-byte aspiration is currently tracked as a component target. Every routine must state its exact caller preconditions, board layout, register inputs/outputs, and missing chess rules. A component is not a complete playable chess game and is not presented as one.

## Current component candidates

| Candidate | Bytes | Contract | Status |
|---|---:|---|---|
| Knight generator, explicit 0x88 check | 35 B | BP source, 128-byte board, standard register initialization | Verified; 1,064 cases; SHA-256 `760009b7cca7badbbb7ca58fbd6a3965c0ac98b59854f086286e52b545a3b033` |
| Knight generator, preloaded registers | 27 B | Preloaded BP/BX/SI/CX, 128-byte board | Verified; 1,064 cases; SHA-256 `9af0308ca9a1c76f36d66a82cf4ea46f0e41b22e2b60414745ba312bfeb840f1` |
| Knight generator, sentinel border | 31 B | BP source, 256-byte board with invalid cells filled as friendly blockers | Verified; 1,064 cases; SHA-256 `f4701a8a0d5f83f02eec58a557f93f120badc28104a9b1b045af5ece88bba3e8` |
| Knight generator, preloaded sentinel border | 23 B | Preloaded BP/BX/SI/CX, 256-byte sentinel board | Verified; 1,064 cases; SHA-256 `118e2c982a93e46878ac98c0d627bb9ad13e9879f3b818cb62fcd929b3d48c94` |
| Knight generator, inline fall-through | 22 B | Direction table precedes entry; no RET; caller owns continuation | Verified; 1,064 cases; SHA-256 `c9d26cb4154f469da6381a6d4bb11b683a86b39af35da16f394597dc388c6dfa`; not standalone |
| Shared knight/king leaper kernel | 35 B | 19 B code + two 8 B tables; preloaded registers; explicit 0x88 check | Verified; 2,128 cases; SHA-256 `a4d3a1199f9fdb1061070cd3b53d65059fca805901f446357b013cef3d08ee6b` |
| Shared bishop/rook/queen ray kernel | 36 B | 28 B code + 8 B direction table; sentinel board | CI pending |
| Combined pseudo-legal movegen bundle | 87 B | 3 kernels + all tables; seven piece profiles | CI pending; not a standalone game |
| Shared knight/king sentinel-border kernel | 31 B | 15 B code + two 8 B tables; preloaded registers; 256-byte sentinel board | CI pending; tests both offset sets |
| Shared knight/king leaper kernel | 35 B | 19 B code + two 8 B tables; preloaded registers; explicit 0x88 check | CI pending; tests both offset sets |

The five verified images passed NASM default and -Ox byte-for-byte equality and were tested over all 64 valid source squares plus 1,000 deterministic random boards, 1,064 cases per image. The destination output is one-byte 0x88 square indices, so the output buffer is at most eight bytes. The 22-byte fall-through variant is a fragment with an external continuation; it is not a callable routine or standalone program. The shared knight/king kernel passed 2,128 oracle cases (1,064 each for knight and king). The ray kernel and 87-byte combined bundle are under CI. All remain move-generation components, not playable games.

## Board representations

The explicit-boundary profiles use a 128-byte 0x88 mailbox board at DS:1000h, with 0=empty, 1=friendly, 2=enemy. They check 0x88 boundaries in code.

The sentinel-border profiles use 256 bytes at DS:1000h. Valid squares use 0=empty, 1=friendly, 2=enemy. Every invalid 0x88 square and every offset 80h..FFh is set to 1. This allows an off-board target to be rejected by the same occupancy check used for friendly pieces, removing the explicit boundary-test instructions. This trades 128 additional bytes of caller-provided board memory for fewer program bytes.

All routines require DS=ES and DF=0, use BP for the source square, and write destination square bytes through ES:DI. Each emitted square is one byte. The output count is the increase in DI.

## Candidate build and verification

```sh
sh programs/chess/dos8086/build-knight.sh
sh programs/chess/dos8086/build-leaper.sh
```

The build script assembles NASM default and -Ox variants, requires byte-identical output, checks each full code-plus-table byte count, compares generated moves against an independent oracle, and tests the exact image using Unicorn in 16-bit x86 mode.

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
