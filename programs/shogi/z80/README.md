# Z80 Shogi microcomponents

This directory contains two verified single-source move-candidate selectors.
They are subroutine payloads, not complete Shogi programs. Neither includes
source-piece search, board initialization, a loader, text I/O, or game flow.

## Verified images

| Source | Size | Code | Direction data | SHA-256 | CI |
|---|---:|---:|---:|---|---|
| `shogi_single_source_v2.asm` | **20 B** | 10 B | 10 B | `431cf0beb2cd1c4630c557e8d67fa4b30461df7028da9b09e676a7c23c65d999` | [run 52671906430](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52671906430) |
| `shogi_single_source.asm` | 21 B | 11 B | 10 B | `a0d399ee2bd0d90b3058c46e0c94edad66fbf72e04a8f89e097df2154c6fd63e` | [run 52669668077](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52669668077) |

Both images use the documented base Z80 instruction set and passed **71
independent mailbox-oracle cases**. Both are assembled and emulated with
`z80==1.2.0`. CI builds and uploads both exact raw binaries.

## 20-byte profile: zero-empty board encoding

This is the smallest measured Z80 profile. Its 10-byte loop is:

```asm
ld a,(de)
inc de
add a,c
ld l,a
ld a,(hl)
or a
ret z
djnz selector
ret
```

The 10 data bytes comprise eight common direction offsets and the two
Knight jumps. The 20-byte size is 10 bytes of code plus all 10 initialized
data bytes. The test writes the exact 20-byte image to
`build/shogi-z80-single-source-v2.bin`.

The 20-byte ABI:

- `HL`: selected source-square address.
- `H`: page shared by the source and every candidate destination; only L is
  replaced for target calculation.
- `C`: low byte of the source address.
- `DE`: pointer to the selected contiguous direction-list slice. It can
  address another page of the same 64KB address space.
- `B`: number of direction offsets, 1 through 8.
- `SP`: valid stack with a return address (normally supplied by CALL).
- Board encoding: `00h` means empty or White-occupied; Black pieces are
  nonzero; `FFh` is the mailbox sentinel.

On finding a target, the routine returns with Z=1, HL=target and B>0.
When all entries are exhausted, B=0. **B is the authoritative no-move
status**; the caller must not infer no-move from the Z flag alone. Board
compaction to the zero-empty encoding is external to the 20-byte image.

## 21-byte predecessor

The predecessor uses the same code/data layout but tests target bytes against
`80h` with `CP 80h`, rather than testing zero with `OR A`. It therefore
expects `80h` for empty or White-occupied squares. All other contract details
and the source/target same-page restriction are unchanged.

## Shared direction data

The eight-byte common sequence is:

`FF 01 0A F6 F5 F7 09 0B`

These are signed offsets -1, +1, +10, -10, -11, -9, +9, +11. The separate
Knight list is `EB ED`, or -21 and -19. The caller selects:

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

## Reproduce the tests

From the repository root:

```sh
python -m pip install "z80==1.2.0"
python programs/shogi/tests/z80_single_source_v2_test.py programs/shogi/z80/shogi_single_source_v2.asm
python programs/shogi/tests/z80_single_source_test.py programs/shogi/z80/shogi_single_source.asm
```

The shared oracle is in `programs/shogi/tests/shogi_move_oracle.py`.

## Limits

Both are one-step pseudo-legal selectors for a caller-selected Black piece.
They do not select a source piece, trace sliders, implement promotion,
hands/drops, nifu, dead-rank restrictions, king safety, check/checkmate,
uchifuzume, repetition, USI, or tournament adjudication. They are not
standalone or playable Shogi software and are not record claims.

For the exact Z80, 8080 and 8086 calling contracts, see
[the cross-architecture size matrix](../docs/microcomponent-size-matrix.md).
