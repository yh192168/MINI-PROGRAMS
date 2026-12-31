# SM83 / Game Boy Shogi microcomponent

The active SM83 helper is a **19-byte linked code/data image** assembled for
the Game Boy CPU. It is a selected-source subroutine payload, not a complete
Game Boy ROM or playable Shogi program.

## Verified image

- Source: `shogi_single_source.s`
- Assembler/linker: SDCC 4.5.0 (`sdasgb`, `sdcc -msm83`)
- Code address: `8000h`
- Code: **11 bytes**
- Direction data: **8 bytes**
- Total linked image: **19 bytes**
- SHA-256: `0e2051c4b0f451b50d581af504e354164fd0dafbc54284bf4256e5ca9df86744`
- Verification: **89 oracle cases**, [CI run 52888618309](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52888618309)

## Code and data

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

The eight direction bytes are `FF 01 0A F6 F5 F7 09 0B`. The former
two-byte Knight list is removed. Knight uses table offset 4, count 2 and
C = source low byte - 10, producing offsets -21 and -19.

## Calling contract

- HL: selected source-square address; H is the shared page.
- C: source low byte, biased by -10 for Knight.
- DE: pointer to the selected contiguous table slice.
- B: number of offsets (1 through 8).
- SP: valid stack with a return address.
- Board encoding: 00h is empty or White-occupied; nonzero means blocked;
  FFh is the mailbox sentinel.

Use B=0 as the no-candidate status. A successful RET Z leaves B positive.
SM83 DEC B also sets Z on exhaustion, so Z alone is ambiguous.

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

## Measurement boundary

The target was assembled and linked to an Intel HEX image at 8000h. The test
extracts the exact contiguous 19-byte segment and verifies its SHA-256.
Execution uses a Z80 emulator for the shared base-opcode subset; this validates
those instructions but is not a full SM83 emulator or a Game Boy boot test.
The image excludes cartridge header, Nintendo logo, startup code, display,
input/audio support, and ROM padding.

## Reproduce

```sh
sudo apt-get install sdcc
python -m pip install "z80==1.2.0"
python programs/shogi/tests/sm83_single_source_test.py programs/shogi/sm83/shogi_single_source.s
```

The active test runs 89 oracle cases, including mailbox edges and top-corner
Knight no-move positions.

## Limits

The helper does not choose a source piece, trace slider rays, implement
promotion, hands/drops, nifu, dead-rank restrictions, king safety,
uchifuzume, checkmate, repetition, USI, or a complete game.
