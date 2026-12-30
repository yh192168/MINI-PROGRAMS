# MOS 6502 Shogi microcomponent

This directory contains a **28-byte MOS 6502 selected-source move-candidate
subroutine**. It is a flat raw binary assembled at origin 8000h and tested
through a real JSR/RTS stack call in py65. It is not a complete Shogi game.

## Verified image

- Source: `shogi_single_source.s`
- Linker configuration: `shogi6502.cfg`
- CPU: NMOS 6502-compatible instruction set
- Assembler/linker: cc65 2.19 ca65/ld65
- Origin: `8000h`
- Code: **18 bytes**
- Direction data: **10 bytes**
- Total raw image: **28 bytes**
- SHA-256: `71f182c139ea7ff6e7c4d192b0337f4f6b19a641a1bc69d9a4eceded30cf382d`
- Oracle: **71 cases passed**
- CI: [run 52678136003](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52678136003)

## Code

```asm
selector:
    lda (vector_ptr),y
    clc
    adc source_low
    tax
    lda board_page,x
    beq found
    dey
    bpl selector
    sec
    rts
found:
    clc
    rts
```

This uses two zero-page bytes for the direction-list pointer and one byte
for the source's low-byte offset. The common board base is 2001h, so the
source and candidate squares use offsets 0..129 in the same 256-byte page.

## Calling contract

- Zero-page $00/$01: pointer to the selected direction-list slice.
- Zero-page $02: source-square offset relative to board base 2001h.
- Y: number of offsets minus one (0..7).
- Board base: 2001h; 00h means empty or White-occupied, nonzero means blocked,
  FFh is a sentinel.
- Stack: valid 6502 stack. The caller uses JSR; the subroutine uses RTS.
- X on success: candidate target offset from board base.
- Carry clear (C=0): a target was found.
- Carry set (C=1): all candidate directions were blocked.

The routine uses the DEY/BPL pattern to walk the table backwards. The list
must contain at most eight entries so that underflow from 00h to FFh ends the
loop. The selected source piece and list length are caller-supplied.

## Why 28 bytes

The code includes two bytes for the indirect-indexed direction-table load,
one byte for CLC, two bytes for ADC from zero page, one byte for TAX, three
bytes for absolute-X board read, two bytes for BEQ, one byte for DEY, two
bytes for BPL, one byte each for SEC/CLC, and one byte for each RTS.

The direct table data is 10 bytes: the eight common offsets and two Knight
offsets. This is not a minimum over all possible 6502 encodings; it is the
smallest candidate measured in this initial experiment.

## Reproduce

From the repository root:

```sh
sudo apt-get install cc65
python -m pip install "py65==1.2.0"
python programs/shogi/tests/mos6502_single_source_test.py programs/shogi/mos6502/shogi_single_source.s programs/shogi/mos6502/shogi6502.cfg
```

The script assembles with ca65/ld65, records the exact binary length and
SHA-256, and tests the subroutine through a 6502 JSR/RTS call. It compares
candidate targets against the shared pure-Python Shogi move oracle.

## Limits

This is a one-step pseudo-legal selector for a caller-selected Black piece.
It does not select a source piece, trace sliding rays, implement promotions,
hands/drops, nifu, dead-rank restrictions, king safety, check/checkmate,
uchifuzume, repetition, USI, or game flow. Source/list selection, board
initialization, and all user interaction are external. It is not a playable
Shogi program or a record claim.

See [the cross-architecture microcomponent matrix](../docs/microcomponent-size-matrix.md)
for comparisons with Z80, Intel 8080 and 8086 candidates.
