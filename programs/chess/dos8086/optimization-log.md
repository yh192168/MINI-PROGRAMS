# DOS 8086 Chess optimization log

## 2026-12-27 — Platform decision

- Primary minimum-size target: 16-bit DOS COM / Intel 8086 assembly.
- Flat COM avoids ELF/MZ headers, C runtime startup, dynamic loading, and linker metadata.
- Toolchain: NASM -f bin; DOS INT 21h for the terminal game.
- The Linux terminal profile remains a reference build.

## 2026-12-27 — Knight and leaper components

- 44 B prototype: source square in SI; local table and output count. GNU as/objcopy probe.
- 37 B revision: removed count accumulator; caller derives count from DI.
- 35 B knight standard and 27 B register-preloaded profiles: NASM default and -Ox byte-identical, 1,064 independent test cases each.
- 31 B sentinel-board and 23 B preloaded sentinel-board knight profiles: 1,064 cases each.
- 22 B inline fall-through knight fragment: 1,064 cases; not a standalone COM or callable routine.
- 35 B shared knight/king and 31 B sentinel shared knight/king kernels: 2,128 cases each.
- 36 B shared bishop/rook/queen sliding kernel: 3,192 cases.
- 83 B and 87 B seven-profile bundles (knight, king, bishop, rook, queen, white pawn, black pawn): 7,448 tests each. These are caller-prepared movegen components, not playable games.

## 2026-12-27 — Standalone DOS COM game

- Added reduced_game.asm, a standalone human-vs-computer DOS COM variant.
- NASM default and -Ox binaries both passed the DOS/8086 Unicorn protocol suite.
- Verified full COM size: 1,074 bytes.
- SHA-256: 8cfd948d033654dc2e40ca5e74b48c3029fd327cf6be8387355614bf9dd1eaf6.
- GitHub Actions run 52044169676 passed.
- Rule scope is deliberately reduced: pseudo-legal move checking, king-capture victory, no check/self-check/pins, castling, pawn double-step, promotion, en passant, repetition, or draw adjudication. Do not describe it as full FIDE chess.

## 2026-12-27 — Signed-piece board integration work

- The 96 B bundle uses one signed board cell per square: negative = moving side, positive = opponent, zero = empty, 0x80 = border sentinel. This enables side reversal with NEG and avoids a separate occupancy map.
- Its first independent CI run assembled a 96 B image but failed in the Python test oracle: negative piece IDs were written directly to bytearray elements. The harness was corrected to encode values as 8-bit bytes and decode them as signed values.
- The 91 B variant further shrinks the pawn code by distinguishing forward and capture phases from the CX count and using signed comparison to reject friends. GNU as/objcopy probe: 91 bytes. NASM default/-Ox and Unicorn verification are pending.
- These signed-board variants remain components, not games, until integrated into and tested as part of the standalone DOS COM executable.
