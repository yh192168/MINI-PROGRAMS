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


## 2026-12-27 — Signed-piece-board bundle results

- Corrected the 96-byte bundle test oracle: Python bytearray values are now stored as unsigned 8-bit values and decoded as signed bytes before comparison. The production machine-code logic was not changed by this test-harness fix.
- The 96-byte signed-piece-board bundle passed NASM default and -Ox byte comparison and 7,448 independent Unicorn cases across knight, king, bishop, rook, queen, white pawn, and black pawn. SHA-256: 3b13dc478424bd819a8ce54210b36d8b7216e07c9a957f6c5fd678aee44b5718.
- Added a 91-byte optimized signed-board variant. It shares one pawn direction table and uses the loop count to distinguish forward movement from diagonal capture checks; signed CMP/JLE rejects non-opponent occupancy. The 91-byte image passed NASM default and -Ox byte comparison and 7,448 independent Unicorn cases. SHA-256: 2565b7cf43df0c9e868d36f932d0c7c45b5958c8cc059539338c73c0556e386a.
- GitHub Actions run 52044629954 passed both 96-byte and 91-byte images, including all seven piece profiles and full table bytes.
- Both are caller-prepared pseudo-legal movegen bundles, not standalone COM games. They still omit check, pins, king safety, castling, pawn double-step, promotion, and en passant.
