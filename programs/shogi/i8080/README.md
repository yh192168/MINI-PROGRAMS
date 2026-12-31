# Intel 8080 Shogi microcomponent

The active Intel 8080 helper is a **20-byte selected-source subroutine**.
It is a flat image assembled at origin 0100h, not a standalone DOS/CP/M
application or a complete Shogi game.

## Verified image

- Source: `shogi_single_source.asm`
- CPU: Intel 8080 base instruction set
- Assembler: Suite8080 0.5.0
- Code: **12 bytes**
- Direction data: **8 bytes**
- Total: **20 bytes**
- SHA-256: `6e21a0f1e59630e39a5f0ebe391e72f674ce7e64c84b833c2cb68eb37204ea47`
- Verification: **89 independent oracle cases**, [CI run 52888611736](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52888611736)

The emulator is I8080Machine from `z80==1.2.0`. Suite8080 is an
early-development assembler, so the version is pinned and the emitted image
is executed under an 8080 CPU model.

## Code and data

The 12-byte loop is:

```asm
ldax d
inx d
add c
mov l,a
mov a,m
ora a
rz
dcr b
jnz selector
ret
```

The eight direction bytes are `FF 01 0A F6 F5 F7 09 0B`. The separate
two-byte Knight table is removed. Knight uses table offset 4, count 2
(`-11,-9`) with C pre-biased by -10, yielding the required `-21,-19`.

## Calling contract

- HL: source-square address; H is the page shared by source and targets.
- C: source low byte, except Knight uses (source low byte - 10) modulo 256.
- DE: pointer into the eight-byte direction table.
- B: number of offsets, 1 through 8.
- SP: valid stack with a return address.
- Board encoding: 00h means empty or White-occupied; nonzero bytes are
  blocked, with FFh used for mailbox sentinels.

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

A found target returns in HL while B remains positive. When the list is
exhausted, B=0. B is authoritative because DCR B also sets Z when it
decrements the final count to zero; Z alone is ambiguous.

## Reproduce

```sh
python -m pip install "suite8080==0.5.0" "z80==1.2.0"
python programs/shogi/tests/i8080_single_source_test.py programs/shogi/i8080/shogi_single_source.asm
```

The harness creates a real stack return address and compares the exact
machine image against the independent mailbox oracle over 89 cases, including
file edges and top-corner Knight positions.

## Limits

The helper does not scan for a source piece, trace slider rays, implement
promotion, hands/drops, nifu, dead-rank restrictions, king safety,
uchifuzume, checkmate, repetition, USI, or game flow. It is not a complete
Shogi program or a Guinness record claim.
