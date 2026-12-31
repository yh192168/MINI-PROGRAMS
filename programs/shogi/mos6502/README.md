# MOS 6502 Shogi microcomponent

The active NMOS 6502 helper is a **23-byte raw code/data image**. It is a
selected-source subroutine, not a standalone computer or complete Shogi game.

## Verified image

- Source: `shogi_single_source.s`
- CPU: NMOS 6502 instruction set
- Assembler/linker: cc65 2.19 (`ca65` / `ld65`)
- Origin: `8000h`
- Code: **15 bytes**
- Direction data: **8 bytes**
- Total: **23 bytes**
- SHA-256: `c1ad92721dfbc72b030bdd338e1e9d88002f522952568788cf035b749a51ecf5`
- Verification: **89 independent oracle cases**, [CI run 52889010836](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52889010836)

The harness enters through a real JSR and returns through RTS. It uses py65
1.2.0 to execute the exact assembled image.

## Code and data

The 15-byte code is:

```asm
lda (vector_ptr),y
clc
adc source_low
tax
lda board_page,x
beq done
dey
bpl selector
done:
rts
```

The direction data is the common eight-byte sequence
`FF 01 0A F6 F5 F7 09 0B`. The separate Knight table is removed. Knight uses
the `-11,-9` entries (table offset 4, count 2), with the source offset
pre-biased by -10.

## Calling contract

- Zero-page $00/$01: selected vector-list pointer.
- Zero-page $02: source offset from page-aligned base $2000. The playable
  mailbox begins at $2001, so ordinary pieces use `source_index + 1`;
  Knights use `source_index + 1 - 10`.
- Y: number of offsets minus one (0 through 7).
- Board page: $2000; mailbox starts at $2001.
- Board bytes: 00h is empty or White-occupied; nonzero is blocked; FFh is
  the sentinel.
- The caller supplies a valid 6502 stack and JSR return address.

On success, X returns the target offset relative to page $2000, with Z=1
and N=0. On exhaustion, DEY underflows Y to FFh and RTS returns with N=1.
**N is the authoritative result flag**; X must be ignored on the no-move path.
The code executes CLC before each ADC, so it does not require the caller to
pre-clear carry.

The common table slices are: Pawn/Lance offset 3 count 1; Knight offset 4
count 2 with -10 source bias; Silver offset 3 count 5; Gold offset 0
count 6; Bishop offset 4 count 4; Rook offset 0 count 4; King offset 0
count 8.

## Reproduce

```sh
sudo apt-get install cc65
python -m pip install "py65==1.2.0"
python programs/shogi/tests/mos6502_single_source_test.py programs/shogi/mos6502/shogi_single_source.s programs/shogi/mos6502/shogi6502.cfg
```

The active test checks 89 independent cases, including all piece classes,
both file edges, top-corner Knight no-move positions, blocked targets, and
deterministic random boards.

## Limits

The helper does not select a source piece, trace sliding rays, implement
promotion, hands/drops, nifu, dead-rank restrictions, king safety,
uchifuzume, checkmate, repetition, USI, board initialization, input/output,
or game flow. It is not a complete Shogi program or a Guinness record claim.
