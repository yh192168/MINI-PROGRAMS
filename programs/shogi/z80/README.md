# Z80 Shogi microcomponents

The active zero-empty selector is an **18-byte raw binary**, including all direction data. It is a selected-source subroutine, not a complete game.

## Verified images

| Source | Size | Code | Data | SHA-256 | Verification |
|---|---:|---:|---:|---|---|
| `shogi_single_source_v2.asm` | **18 B** | 10 B | 8 B | `713339038b9a12b19723e2796565210a3b3e931fbe26b77e7e1b1877d9fc5cf2` | 89 oracle cases; [CI run 52888604703](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52888604703) |
| `shogi_single_source.asm` | 21 B | 11 B | 10 B | `a0d399ee2bd0d90b3058c46e0c94edad66fbf72e04a8f89e097df2154c6fd63e` | Historical predecessor; 71 cases; [run 52669668077](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52669668077) |

## 18-byte zero-empty selector

The code is 10 bytes:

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

The full data is the eight-byte common vector sequence
`FF 01 0A F6 F5 F7 09 0B`, representing `-1,+1,+10,-10,-11,-9,+9,+11`.
The separate two-byte Knight list is no longer needed. Knight uses table
offset 4, count 2 (`-11,-9`), while the caller biases C by -10:
`(source_low - 10) + (-11,-9) = source_low + (-21,-19)`.
The data reduction costs no additional instructions.

## Calling contract

- HL: selected source-square address; H is the page shared by source and targets.
- C: source address low byte; for Knight, (source low byte - 10) modulo 256.
- DE: pointer to the selected slice of the eight-byte table.
- B: number of offsets, 1 through 8.
- SP: valid stack with a return address.
- Board encoding: 00h is empty or White-occupied; nonzero bytes are blocked; FFh is the mailbox sentinel.

| Piece | Table offset | Count | C adjustment |
|---|---:|---:|---:|
| Pawn | 3 | 1 | 0 |
| Lance | 3 | 1 | 0 |
| Knight | 4 | 2 | -10 |
| Silver | 3 | 5 | 0 |
| Gold | 0 | 6 | 0 |
| Bishop | 4 | 4 | 0 |
| Rook | 0 | 4 | 0 |
| King | 0 | 8 | 0 |

Success returns Z=1, HL=target, B>0. Exhaustion returns B=0, Z=0:
DJNZ preserves the Z flag from the last board-byte test.

## Reproduce

```sh
python -m pip install "z80==1.2.0"
python programs/shogi/tests/z80_single_source_v2_test.py programs/shogi/z80/shogi_single_source_v2.asm
```

The active test compares the exact binary against the independent Python
mailbox oracle over 89 cases, including file edges and top-corner Knight cases.

## Limits

The helper checks one-step pseudo-legal destinations for a caller-selected
Black piece. It does not select a source, trace sliding rays, implement
promotion, hands/drops, nifu, dead-rank restrictions, king safety,
uchifuzume, checkmate, repetition, USI, board setup, text I/O, or game flow.
It is not a playable Shogi program or a Guinness record claim.
