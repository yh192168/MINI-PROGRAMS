# Bit-level and index arithmetic experiments

This document tracks the second-stage size experiments for the strict-input i386 player. These profiles are experimental and must not replace the general stream-I/O baseline unless all protocol and rule tests pass.

## Existing compact representations

- Board pieces use a compact byte code: four low bits select the piece kind and one bit selects the side.
- A board move is a packed 16-bit value: 7 bits for the source square, 7 bits for the destination, and 2 bits for promotion.
- Binary protocol move frames are two bytes.

Packing the 81-square board into 5-bit fields or converting all pieces into bitboards could reduce runtime memory, but the current record metric is executable file length. Those approaches add extraction/update logic and are not assumed to reduce the executable.

## New arithmetic candidates

- `MINI_SHOGI_FLAT_RANK_TESTS`: replace division by 9 for promotion zones and dead-rank drop rules with comparisons against square-number thresholds.
- `MINI_SHOGI_MAILBOX_FAST_INDEX`: simplify mailbox coordinate conversion using the known 11-column padded-board geometry.
- Both features are measured separately and together on top of the strict-input candidate with BSS initialization, compact start tables, compact i386 startup, tight ELF section layout, and atomic two-byte frame I/O.

The atomic I/O candidate is a narrower transport contract than a general byte stream: each two-byte protocol frame is expected to arrive in a single read and be accepted in a single write. It remains separately labelled and must not be compared as though it supports arbitrary fragmented stream delivery.
