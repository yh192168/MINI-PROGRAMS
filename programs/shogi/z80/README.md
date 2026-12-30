# Z80 Shogi microcomponent

This directory contains a **21-byte Z80 single-source move-candidate selector**.
It is a subroutine payload, not a complete Shogi program, and it does not
include a loader, board initializer, source-piece search, user interface, or
game manager.

## Verified image

- Source: `shogi_single_source.asm`
- CPU: documented base Z80 instruction set
- Origin: `8000h`
- Code: 11 bytes
- Initialized direction data: 10 bytes (8 shared offsets + 2 Knight offsets)
- Total raw binary: **21 bytes**
- SHA-256: `a0d399ee2bd0d90b3058c46e0c94edad66fbf72e04a8f89e097df2154c6fd63e`
- Test: 71 independent mailbox-oracle cases passed
- CI: [run 52669668077](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52669668077)

## Calling contract

The caller must choose the source square and appropriate direction list, set
the registers, place a valid return address on the stack (normally with
`CALL`), and provide a board with these semantics:

- `HL`: source-square address.
- `H`: the 256-byte page shared by the source and all candidate destinations.
- `C`: low byte of the source address; the routine preserves it while
  calculating each target.
- `DE`: pointer to the selected contiguous direction-list slice. The list
  may be in another page of the same 64KB address space.
- `B`: number of offsets in the list (1 through 8).
- `SP`: valid stack with a return address.
- Board byte `80h`: empty or White-occupied; every other byte is treated as
  blocked. The helper does not distinguish an empty square from a capture.

On a found destination, the routine returns with Z=1 and HL equal to the
candidate target. When all entries are exhausted, it returns with Z=0 and
B=0. HL then contains the last candidate address; the caller must inspect Z/B
to detect failure rather than treating HL as a valid destination.

## Direction-list layout

The eight-byte common table is:

`FF 01 0A F6 F5 F7 09 0B`

These are signed 8-bit offsets: -1, +1, +10, -10, -11, -9, +9, +11.
The separate Knight list is:

`EB ED`

These are -21 and -19. The caller selects these slices:

| Piece | Table slice | Count |
|---|---|---:|
| Pawn | Common + 3 | 1 |
| Lance | Common + 3 | 1 |
| Knight | Knight + 0 | 2 |
| Silver | Common + 3 | 5 |
| Gold | Common + 0 | 6 |
| Bishop | Common + 4 | 4 |
| Rook | Common + 0 | 4 |
| King | Common + 0 | 8 |

This is the core data compression: most movement sets are contiguous slices of
one shared ordered sequence. Only Knight needs separate data.

## Reproduce the test

From the repository root:

```sh
python -m pip install "z80==1.2.0"
python programs/shogi/tests/z80_single_source_test.py programs/shogi/z80/shogi_single_source.asm
```

The test assembles the exact source, writes the binary to
`build/shogi-z80-single-source.bin`, hashes it, and runs the 71 cases in the
Z80 emulator against the shared pure-Python Shogi oracle.

## Rule limitations

This is a one-step pseudo-legal candidate selector for a caller-selected
Black piece. It does not scan for a source piece, implement sliding-piece
rays, promotions, hands/drops, nifu, dead-rank restrictions, king safety,
check/checkmate, uchifuzume, repetition, USI, or adjudication. It is not a
playable Shogi program and its 21-byte result is not a Guinness record claim.

For byte-counting comparisons with the 8086 payloads, see
[the cross-architecture microcomponent matrix](../docs/microcomponent-size-matrix.md).
