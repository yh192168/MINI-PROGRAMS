# Z80 / 354-byte research track

Status: architecture study only. No Z80 Shogi program is claimed yet.

## Why this is a separate track

The current Linux x86-64 freestanding executable is a useful engineering
baseline, but its ELF loader metadata and Linux syscall interface are
structural overhead at a 354-byte scale. The public 354-byte chess example
uses a Z80-class target and platform ROM services. A Shogi attempt at the
same scale should therefore be measured on a comparable small-machine model,
not presented as a 5 KB Linux ELF comparison.

This track is independent of the existing C11 rules engine and the
`experiment/x86-startpos-asm` branch. No third-party chess source is copied.
Only general techniques (compact piece codes, sentinel boards, vector tables,
and ROM-assisted I/O) are considered.

## Measurement contract

Record three sizes separately:

1. **Occupied program bytes**: executable instructions and initialized data
   emitted for the program.
2. **Loader/container bytes**: TAP/TZX or other transfer wrapper, reported
   separately.
3. **Runtime workspace**: board, move buffers, and stack in RAM, reported
   separately and not silently mixed with program bytes.

Any ROM routines, fixed memory addresses, required machine model, and
initialization assumptions must be listed. The metric must be confirmed
against the eventual Guinness application requirements before claiming a
record comparison.

## Platform candidate

Initial candidate: 48K ZX Spectrum / Z80 with its ROM keyboard and character
output routines. This mirrors the kind of ROM-assisted environment used by
the compact chess prior art. It is a candidate platform, not a final record
decision.

The ROM entry points and register contracts must be checked against a
reliable Spectrum ROM reference and exercised in an emulator before they are
used in a size claim.

## Board and piece representation candidate

Use an 11-column mailbox workspace with 13 rows:

- Active board: 9 columns by 9 rows.
- One sentinel column on each side.
- Two guard rows at the top and bottom to cover Shogi knight jumps.
- Candidate direction offsets: `-12,-11,-10,-1,+1,+10,+11,+12`.
- Sentinel cells use a value distinct from every legal piece code.

Candidate piece byte:
- `0`: empty.
- Low four bits: base/promoted piece kind.
- Bit 4: side-to-move colour.
- `0xFF`: off-board sentinel.

This is a candidate layout to measure, not an adopted implementation. It
must be compared with a compact 9x9 layout using explicit rank/file checks;
initialization cost and move-generation cost both count.

## Feature tiers — never mix their claims

### Tier A: tiny board-game prototype

- Standard 9x9 start position.
- Human submits a board move; program returns a computer move.
- Pseudo-legal movement only.
- No drops, no promotion, no self-check filtering, and no full game-end
  adjudication.

This tier is only a size experiment. It must not be described as complete
Shogi.

### Tier B: Shogi subset

Add promotion and king-safety validation, then drops and their restrictions.
Each feature gets a separate measured build and regression tests. The
no-drop mode remains explicitly labelled as a variant.

### Tier C: rules-complete reference

Keep the full C11 engine as the correctness oracle. Compare every Z80 move
decision and state transition against fixtures generated independently from
the reference engine. Add all Shogi rules before describing this tier as
rules-complete.

## Implementation sequence

1. Assemble a standalone Z80 board initializer and measure code/data bytes.
2. Run it in a Z80 emulator and verify the exact 9x9 initial arrangement and
   sentinel borders.
3. Implement one-step and sliding move enumeration with vector tables.
4. Add a simple deterministic computer move selector.
5. Add human input/output via documented ROM calls.
6. Add captures, promotion, drops, check legality, and adjudication as
   separately tested increments.
7. Keep each size/feature tier in its own report. Never count code omitted
   from a restricted build as though it were present.

## Validation and toolchain

- Use a Z80 assembler to produce the raw binary and report the exact output
  length. Debian/Ubuntu package metadata lists `z80asm` as a Z80 assembler.
- Use the Z80Ex CPU emulator as an instruction-level test harness. It exposes
  memory read/write callbacks and single-step CPU execution through a C API.
- Test assembly output in the emulator, not just whether it assembles.
- Keep a reference transcript suite for start position, edge-of-board moves,
  captures, promotion, drops, and rejected illegal moves according to each
  tier's declared feature set.

Tool references:
- Z80 assembler package: https://packages.ubuntu.com/noble/devel/z80asm
- Z80Ex emulator and API: https://github.com/lipro/z80ex
- Z80Ex installation notes: https://github.com/redcode/Z80/wiki/Installation
- Compact chess prior-art notes in this repository: `docs/prior-art-and-techniques.md`

## Current conclusion

The verified Linux x86-64 experiment is still the practical reference at
5,208 stripped bytes. It is not close to the 354-byte goal. The next real
354-byte experiment must be a native small-CPU program with an explicit
ROM/runtime contract. No Z80 Shogi byte count or playable Z80 engine is
claimed until assembly, emulation, and move tests exist.
