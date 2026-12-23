# Bit-level and index arithmetic experiments

This document tracks second-stage executable-size experiments for the strict-input i386 Shogi player. All compact profiles are experimental; they must not replace the generic build unless the corresponding rule and protocol tests pass.

## Existing compact representations

- Board pieces use a compact byte code: four low bits select the piece kind and one bit selects the side.
- A board move is a packed 16-bit value: 7 bits for the source square, 7 bits for the destination, and 2 bits for promotion.
- Binary protocol move frames are two bytes.

Packing the whole board into 5-bit fields or converting all pieces into bitboards is not assumed to reduce executable size: extraction and update logic can cost more bytes than the saved data movement.

## Measured arithmetic candidates

- `MINI_SHOGI_FLAT_RANK_TESTS`: replace division by 9 for promotion zones and dead-rank drop rules with comparisons against square-number thresholds. Saved 32 bytes.
- `MINI_SHOGI_MAILBOX_FAST_INDEX`: simplify 11-column mailbox to 9x9 square conversion. Saved 12 bytes.
- `MINI_SHOGI_BIT_PIECE_MAP`: transform promoted piece IDs with bit operations. This increased image sizes (3,177 to 3,181 bytes alone, and 3,133 to 3,141 bytes combined); rejected.
- `MINI_SHOGI_LANCE_GENERIC_SLIDE`: reuse the generic mailbox sliding-piece routine for lance movement. Saved 38 bytes in the overlapped ELF32 profile.
- `MINI_SHOGI_DIRECT_ATTACK`: a direct attack-generation path increased the tested size by 606 bytes; rejected.
- `MINI_SHOGI_DROP_SINGLE_ROLLBACK`: merged drop rollback paths increased size by 3 bytes; rejected.

## Fixed drop buffer capacity

The tiny standard-start profile always passes a non-null `Drop[523]` buffer to drop generation. In a valid Shogi position both kings occupy board squares. The maximum candidate destinations across the seven hand-piece types are:

`4 × 79 + 2 × 72 + 63 = 523`

The four unrestricted types (gold, silver, bishop, rook) can each use at most 79 squares; pawn and lance each exclude one dead rank (72); knight excludes two dead ranks (63). Nifu only decreases the count. A compile-time-only `MINI_SHOGI_FIXED_DROP_CAPACITY` profile removes the redundant output-capacity checks solely from drop generation; general-purpose calls retain the safe checked behavior. Board-move array checks are deliberately unchanged because no equally tight proven bound has been accepted for their pseudo-legal count.

## Transport contracts

The atomic I/O candidate assumes every two-byte input frame is supplied in a single read and every reply is accepted in a single write. The full-stream candidate handles fragmented input; its test writes the first byte and then the second byte separately. These are distinct contracts and their sizes must remain separately labelled.

## ELF format caveat

The overlapped ELF32 candidate places one PT_LOAD program header at file offset 32, overlapping normal section-table metadata. It runs on the tested Linux i386 loader but is intentionally non-canonical and not a portable ELF file. Preserve a conventional one-PT_LOAD ELF32 candidate separately.


## Latest result — Fixed drop-buffer bound

`MINI_SHOGI_FIXED_DROP_CAPACITY` omits the per-candidate capacity check only in the tiny standard-start build, whose drop generator always receives a non-null 523-element array. The proof is `4*79 + 2*72 + 63 = 523`; see `tests/fixed_drop_capacity_test.c`, which constructs the maximum candidate position and checks a canary after the array.

CI run #493 passed all 20 jobs and the exact 523-candidate/no-overflow test. The overlapped ELF32 atomic-frame profile fell from 3,075 to **3,067 bytes**. Explicit drop prevalidation plus trusted-generated-drop application was 3,085 bytes and is rejected. The 3,067-byte artifact SHA-256 is `574f3c308b539537c7dc089005494b84fb9bf109e781d60c3d30af0bb4595ab2`.


## Latest piece-code experiment

`MINI_SHOGI_EQUAL_PIECE_TESTS` plus `MINI_SHOGI_TABLE_CAPTURE_MAP` and `MINI_SHOGI_TABLE_PROMOTION_MAP` reduced the atomic overlapped ELF32 profile from 3,067 to **3,011 bytes**. Individual results: exact piece tests 3,043, capture table 3,043, promotion table 3,059, both tables 3,035, and exact tests + both tables 3,011. The best SHA-256 is `57fa2d298f829ca6714b5dc3637eca794eaf7a9e05f6f1e1ab7edc3be62642b5`.

A full rules-test build with those macros is now included in the size-report job, pending CI. The earlier generic bit-piece arithmetic transformation increased executable size and remains rejected.
