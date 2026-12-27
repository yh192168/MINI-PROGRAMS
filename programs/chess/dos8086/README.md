# Chess — DOS 8086 COM minimization

Status: a standalone reduced-rules human-vs-computer DOS COM game is verified at 1,074 bytes. Separate pseudo-legal move-generation components measure 22 bytes (inline fragment), 31–36 bytes (callable kernels), and 83/87/91/96 bytes (combined bundles). Full FIDE-rule chess is not yet implemented in the compact DOS game.

## Primary platform

The primary target is a flat 16-bit DOS COM binary assembled directly by NASM.

- CPU: Intel 8086-compatible real mode.
- Executable: DOS COM raw binary loaded at offset 0100h.
- Assembler: NASM, output format bin; no C compiler, linker, C runtime, or dynamic loader.
- Interface: plain ASCII terminal text; no GUI or graphics.
- I/O: DOS INT 21h character and buffered-input services.

DOS and its interrupt services are external runtime dependencies. They are not part of the COM file; this is disclosed. The primary byte count is the complete file, including machine code, embedded tables, strings, and initial-position data.

## Verified standalone game

| Profile | Size | Status |
|---|---:|---|
| Reduced-rules human-vs-computer terminal game | **1,074 B** | NASM default and -Ox builds passed independent Unicorn DOS/8086 protocol tests |

SHA-256: 8cfd948d033654dc2e40ca5e74b48c3029fd327cf6be8387355614bf9dd1eaf6

GitHub Actions: https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52044169676

The human plays White and enters coordinate moves such as e2e3; q quits. The computer plays Black and chooses the first pseudo-legal move in deterministic board-scan order. The board is rendered as ASCII.

This is explicitly a reduced-rules variant, not FIDE-legal chess. It supports ordinary piece movement patterns and captures, but omits check, self-check and pin filtering, castling, pawn double-step, promotion, en passant, repetition, and draw adjudication. Capturing the king ends the game. A computer position with no pseudo-legal move ends the game. The AI is a deterministic move demonstrator, not a strategic search engine.

The 1,074-byte count includes the full COM file. The 256-byte board is runtime memory in the DOS COM segment, not embedded board storage.

## Verified small components

These measurements are not the size of a standalone playable chess game.

| Candidate | Bytes | Scope | Verification |
|---|---:|---|---|
| Knight pseudo-legal generator | 35 B | Caller-provided 0x88 board | 1,064 cases |
| Knight, preloaded registers | 27 B | Same board, more register preconditions | 1,064 cases |
| Knight, sentinel-padded board | 31 B | 256-byte padded board | 1,064 cases |
| Knight, preloaded sentinel board | 23 B | Same with preloaded registers | 1,064 cases |
| Knight inline fall-through fragment | **22 B** | No RET; caller provides continuation | 1,064 cases |
| Shared knight/king kernel | 35 B | Both leaper tables in one image | 2,128 cases |
| Sentinel shared knight/king kernel | 31 B | Same with padded board | 2,128 cases |
| Bishop/rook/queen ray kernel | 36 B | Shared sliding-move loop | 3,192 cases |
| Combined seven-profile movegen bundle | **83 B** | Knight, king, bishop, rook, queen, both pawn colors | 7,448 cases |
| Combined seven-profile movegen bundle | 87 B | Same profiles with separate pawn tables | 7,448 cases |
| Signed-piece-board combined bundle | **91 B** | All seven pseudo-legal move classes; shared pawn table | 7,448 cases |
| Signed-piece-board combined bundle | 96 B | Same behavior with slightly larger pawn kernel | 7,448 cases |

The 83-byte and 87-byte bundles include all kernels and tables, but still require caller-provided board memory, registers, and a caller. They do not implement king-safety, check, pins, castling, pawn double-step, promotion, en passant, terminal adjudication, human input, or board rendering. They are not standalone chess games.

The 22-byte fragment also requires preloaded registers and a continuation immediately after the fragment. It is neither a complete COM program nor a callable routine.

## Signed-piece board experiments

A signed-piece board stores piece ownership and type in one byte: negative values are the moving side, positive values are the opponent, zero is empty, and 0x80 is the border sentinel. Both compact images now pass NASM default/-Ox equality and 7,448 independent Unicorn cases across seven move classes. The **96-byte** version uses a longer pawn kernel; the **91-byte** version shares the pawn table and uses signed comparisons to shorten pawn captures. SHA-256 values: 96 B 3b13dc478424bd819a8ce54210b36d8b7216e07c9a957f6c5fd678aee44b5718; 91 B 2565b7cf43df0c9e868d36f932d0c7c45b5958c8cc059539338c73c0556e386a. GitHub Actions run 52044629954 passed both. These are still move-generation bundles, not standalone games.

## Build and verification

Build scripts in this directory assemble raw binaries, compare NASM default and -Ox outputs byte-for-byte, test the exact bytes in Unicorn 16-bit x86 mode, and report complete sizes and SHA-256 hashes. The standalone game is built with:

    sh programs/chess/dos8086/build-reduced-game.sh

## Size target and record status

The 100-byte target applies to a declared component or bundle profile, not automatically to a complete interactive game. Every register precondition, caller-provided memory area, omitted rule, and external runtime service must be stated. A component result must never be described as a complete playable game.

No Guinness title has been approved and no record has been certified.
