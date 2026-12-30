# SM83 / Game Boy Shogi microcomponent

This directory contains a **21-byte SM83-assembled single-source selector**.
It is a code/data helper payload, not a complete Game Boy ROM and not a
playable Shogi program.

## Verified image

- Source: `shogi_single_source.s`
- Assembler: SDCC 4.5.0 `sdasgb`
- Linker: SDCC 4.5.0 for `-msm83`
- Code address: `8000h`
- Code: **11 bytes**
- Direction data: **10 bytes**
- Linked code/data image: **21 bytes**
- SHA-256: `6b01c894961d04971bf1fa8be4d1232a22539103dd765b2a8faa5a3f79c2bedc`
- Oracle tests: **71 cases passed**
- CI: [run 52679561877](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52679561877)

## Code

```asm
ld a,(de)
inc de
add a,c
ld l,a
ld a,(hl)
or a
ret z
dec b
jr nz,selector
ret
```

The direction data is the same ten-byte shared layout as the Z80/8080
versions:

- Common eight-byte sequence: `FF 01 0A F6 F5 F7 09 0B`.
- Knight two-byte sequence: `EB ED`.

## Calling contract

- `HL`: selected source-square address.
- `H`: page shared by the source and all candidate squares; the routine
  replaces only L when calculating a target.
- `C`: low byte of the source address.
- `DE`: pointer to the chosen contiguous direction-list slice.
- `B`: number of offsets in that list (1 through 8).
- `SP`: a valid stack with a return address (normally supplied by CALL).
- Board encoding: `00h` means empty or White-occupied; Black pieces are
  nonzero; mailbox sentinels are `FFh`.

On finding an available square, `RET Z` returns with Z=1, HL equal to the
target, and B still positive. When every candidate is blocked, DEC B reaches
zero and also sets Z=1. **B=0 is therefore the authoritative no-candidate
status**; Z alone does not distinguish success from failure.

The caller selects the source piece/list, initializes the board, and supplies
the register state. Board compaction is not included in the 21-byte image.

## Measurement and test boundary

The test assembles with SDCC's Game Boy assembler, links the SM83 target to an
Intel HEX image beginning at 8000h, extracts the contiguous 21-byte code/data
segment, and verifies its SHA-256. The 71-case execution test uses the Z80
emulator for the shared base-opcode subset in this routine:
`LD A,(DE)`, `INC DE`, `ADD A,C`, `LD L,A`, `LD A,(HL)`, `OR A`,
`RET Z`, `DEC B`, `JR NZ`, and `RET`. For these instructions, the
relevant register, memory and Z-flag behavior is shared.

This is **not** a full SM83 emulator or a Game Boy boot test. The result does
not include the cartridge header, Nintendo logo, startup code, LCD driver,
input, sound, ROM padding, or a complete Game Boy game. It should be compared
with the 20-byte Z80 and 22-byte Intel 8080 helpers as a selected-source
subroutine, not as a complete ROM.

## Reproduce

From the repository root:

```sh
sudo apt-get install sdcc
python -m pip install "z80==1.2.0"
python programs/shogi/tests/sm83_single_source_test.py programs/shogi/sm83/shogi_single_source.s
```

The shared independent reference model is
`programs/shogi/tests/shogi_move_oracle.py`.

## Limits

This only checks one-step pseudo-legal destinations for a caller-selected
Black piece. It does not search for source pieces, trace slider rays, handle
promotion, hands/drops, nifu, dead-rank rules, king safety, uchifuzume,
checkmate, repetition, USI, or multi-ply play. It is not a standalone Shogi
computer or a Guinness record claim.

See [the cross-architecture microcomponent matrix](../docs/microcomponent-size-matrix.md)
for all measured Z80, SM83, 8080, 6502 and 8086 helper profiles.
