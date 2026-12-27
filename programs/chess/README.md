# Chess

Status: readable orthodox 0x88 reference engine; a 3,536-byte freestanding Linux FEN-to-UCI candidate; a 1,074-byte standalone DOS COM reduced-rules human-vs-computer game; and separate smaller DOS 8086 move-generation components.

The C reference engine implements orthodox movement, captures, check detection, legal-move filtering, castling, en passant, all four promotion choices, checkmate, stalemate, FEN input, and UCI coordinate output. Its deterministic opponent selects the first legal move in generation order. Repetition and complete draw adjudication remain out of scope.

## Primary size-minimization platform

The primary minimum-size direction is a flat 16-bit DOS COM binary assembled directly by NASM. It avoids ELF/MZ headers, dynamic loading, C runtime startup, and linker-generated metadata. DOS and its interrupt services are external runtime dependencies and are disclosed.

See the DOS 8086 development plan, behavior contracts, and optimization log under dos8086/.

## Standalone DOS COM playable profile

The 1,074-byte DOS COM program lets a human play White against a deterministic computer opponent using coordinate text input. It draws an ASCII board, validates moves against its pseudo-legal move list, updates the board, prints computer replies, and supports quitting. Its SHA-256 is 8cfd948d033654dc2e40ca5e74b48c3029fd327cf6be8387355614bf9dd1eaf6; GitHub Actions run 52044169676 passed the DOS/8086 tests.

This is a reduced-rules variant, not full FIDE chess. It omits check/self-check/pin legality, castling, pawn double-step, promotion, en passant, repetition, and draw adjudication. King capture ends the game; the computer selects the first pseudo-legal move in deterministic scan order. The full 1,074-byte COM file includes its code, strings, move tables, and starting position; it does not include DOS itself.

## Verified DOS 8086 components

These are component measurements, not complete playable-game sizes.

| Candidate | Bytes | Verification |
|---|---:|---|
| Knight pseudo-legal generator, standard registers | 35 | 1,064 independent 8086 cases |
| Knight generator, registers preloaded | 27 | 1,064 cases |
| Knight generator, sentinel-padded board | 31 | 1,064 cases |
| Knight generator, preloaded sentinel board | 23 | 1,064 cases |
| Knight inline fall-through fragment | 22 | 1,064 cases; not callable or standalone |
| Shared knight/king kernel, explicit bounds | 35 | 2,128 cases |
| Shared knight/king kernel, sentinel border | 31 | 2,128 cases |
| Shared bishop/rook/queen ray kernel | 36 | 3,192 cases |
| Combined seven-profile bundle | 83 | 7,448 cases |
| Combined seven-profile bundle | 87 | 7,448 cases |

All verified images include embedded tables, and NASM default and -Ox outputs were compared byte-for-byte. The 22-byte image is a preloaded-register inline fragment with caller continuation. The 83/87-byte images are caller-prepared pseudo-legal move-generation bundles; they omit king-safety and special chess rules. None is a complete playable game.

## Verified signed-piece-board bundles

The 96-byte and **91-byte** bundles store side and piece type in one signed board byte. Both pass NASM default/-Ox byte equality and 7,448 independent Unicorn tests across seven caller-selected move classes. The 91-byte image shares the pawn table and shortens capture filtering with signed comparisons. SHA-256 values: 96 B 3b13dc478424bd819a8ce54210b36d8b7216e07c9a957f6c5fd678aee44b5718; 91 B 2565b7cf43df0c9e868d36f932d0c7c45b5958c8cc059539338c73c0556e386a. GitHub Actions run 52044629954 passed. These remain pseudo-legal caller-prepared components, not complete games.

## Existing Linux reference candidate

| Candidate | Complete ELF bytes | Compiler flags |
|---|---:|---|
| Freestanding FEN → legal UCI | 3,536 | GCC 15.2.0, -Oz -flto -fno-ipa-cp, CHESS_TINY_PROFILE |

The complete loadable ELF image includes its ELF and program headers. It uses only Linux x86-64 read/write/exit syscalls, with no C library or dynamic loader. It returns the first legal move and does not search for a strategically strong move.

## Verification and record policy

Every candidate records its complete file bytes, CPU/platform, file format, toolchain, flags, SHA-256, runtime dependencies, input/output contract, and tested feature set. A fragment is never described as a standalone executable. A component is never described as a playable chess game.

No Guinness title has been approved and no record has been certified.

## Build and test

From the repository root:

    make -C programs chess-build
    make -C programs test
    make -C programs size
    sh programs/chess/dos8086/build-reduced-game.sh
    sh programs/chess/dos8086/build-knight.sh
    sh programs/chess/dos8086/build-leaper.sh
    sh programs/chess/dos8086/build-ray.sh
    sh programs/chess/dos8086/build-movegen-bundle.sh
    sh programs/chess/dos8086/build-movegen-bundle-shared-pawn.sh
