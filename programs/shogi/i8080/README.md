# Intel 8080 Shogi microcomponent

This directory contains a **22-byte Intel 8080 selected-source move-candidate
subroutine**. It is a raw COM-format image assembled at origin 0100h, but in
the emulator test it is invoked with a normal stack return address and
returns to the caller's HLT instruction. It is not a complete game, does not
search for a source piece, and does not initialize the board.

## Verified image

- Source: `shogi_single_source.asm`
- CPU: Intel 8080 instruction set
- Origin: `0100h`
- Code: **12 bytes**
- Direction data: **10 bytes**
- Total: **22 bytes**
- SHA-256: `5174d3aefde6c642a70a3faa7568155fd08d1ca4e157701de4beed57bf772da1`
- Oracle tests: **71 cases passed**
- CI: [run 52674336090](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52674336090)

Assembler: Suite8080 0.5.0. Emulator: `I8080Machine` from
`z80==1.2.0`. Suite8080 is an alpha/early-development assembler, so the
repository also pins the package version and tests the resulting machine
image under an 8080 CPU model.

## Code and ABI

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

The caller provides:

- `HL`: selected source-square address.
- `H`: the page shared by the source and all candidate destinations.
- `C`: low byte of the source address.
- `DE`: selected direction-list pointer.
- `B`: number of offsets (1 through 8).
- `SP`: valid stack with a return address.
- Board encoding: `00h` for empty or White-occupied, any nonzero byte for
  blocked squares, with `FFh` used for mailbox sentinels. Black pieces are
  encoded as nonzero classes.

A found target returns in HL while B remains positive. If every direction is
blocked, B reaches zero. **B is the authoritative status register**.
The Z flag is not a unique success indicator: `ORA A` sets it for an
available target, while `DCR B` also sets it when the last loop count
decrements to zero.

## Direction data

The 10 bytes are the same shared table as the 20-byte Z80 version:

- Common 8-byte table: `FF 01 0A F6 F5 F7 09 0B`.
- Knight 2-byte table: `EB ED`.

All piece-list offsets are identical to the table in
[the Z80 component README](../z80/README.md).

## Why 22 bytes instead of 20?

The Z80 routine uses the two-byte `DJNZ` instruction, which combines
decrementing B and branching when B is nonzero. The Intel 8080 has no
equivalent single instruction in its base ISA. It uses `DCR B` (one byte)
followed by `JNZ address` (three bytes). The loop is therefore two bytes
larger, while direction data remains 10 bytes.

## Reproduce the test

```sh
python -m pip install "suite8080==0.5.0" "z80==1.2.0"
python programs/shogi/tests/i8080_single_source_test.py programs/shogi/i8080/shogi_single_source.asm
```

The test creates `build/shogi-i8080-single-source.com`, records its exact
size and SHA-256, and checks it against the shared independent Python
mailbox-move oracle.

## Limits

This is a one-step pseudo-legal selector for a caller-selected Black piece.
The caller supplies the board, source square, vector-list pointer and count.
No source scanning, sliding rays, promotion, hands/drops, nifu, dead-rank
restrictions, king safety, check/checkmate, uchifuzume, repetition, USI, or
game flow is included. It is not a complete Shogi program or a record claim.

See [the cross-architecture microcomponent matrix](../docs/microcomponent-size-matrix.md)
for comparison with the 20-byte Z80 version and the 8086 payloads.
