# Chess DOS COM behavior contracts

## Profile A — complete terminal game

A candidate may claim this profile only after it:

- starts from a standard chess initial position;
- accepts a human coordinate move repeatedly;
- rejects moves illegal under the published rule set;
- updates board state correctly;
- generates and applies a legal computer reply;
- handles checkmate or stalemate if those outcomes are claimed;
- displays the board with plain terminal text;
- runs as a standalone DOS COM file without an uncounted chess engine.

A reduced-rule game is permitted as a research profile, but every omitted feature must be disclosed.

## Profile B — callable knight pseudo-legal destination generator

The 35-byte standard and 27-byte preloaded profiles are callable routines. They enumerate knight destination squares, but do not validate king safety, pins, check, or source-piece identity.

### Explicit-boundary profile

- BP: source square in 0x88 form.
- DI: output byte-buffer offset, capacity eight bytes.
- DS=ES; DF=0.
- DS:1000h: 128-byte 0x88 board; 0=empty, 1=friendly, 2=enemy.
- Routine initializes the direction pointer and direction count.
- Friendly and off-board destinations are omitted; empty and enemy squares are emitted.

### Register-preloaded profile

- BP: source square.
- BX: 1000h board base.
- SI: address of the embedded eight-byte knight direction table.
- CX: 8.
- DI: output byte-buffer offset, capacity eight bytes.
- DS=ES; DF=0.
- DS:1000h: 128-byte 0x88 board with 0=empty, 1=friendly, 2=enemy.

### Sentinel-border profiles

The 31-byte and 23-byte profiles replace the explicit 0x88 check with a 256-byte board contract:

- valid board squares use 0=empty, 1=friendly, 2=enemy;
- every invalid 0x88 square and every offset 80h..FFh is set to 1;
- BP is the source square;
- DS=ES and DF=0;
- the standard profile initializes BH=10h and the direction table/count itself;
- the preloaded profile requires BX=1000h, SI pointing to the embedded table, and CX=8.

The sentinel-board contract is safe only for the documented source-square and knight-offset range. The verifier tests all 64 valid source squares and 1,000 deterministic random board states.

### Inline fall-through profile

The 22-byte profile stores its eight-byte direction table at offset 0100h and begins code at 0108h. The caller must set SI=0100h, BP to the source square, BX=1000h, CX=8, DI to the output buffer, DS=ES, and DF=0. Execution falls through to the caller continuation at the byte immediately after the 22-byte fragment. It has no RET and is not a standalone COM executable or callable routine.

## Output contract

The callable and fall-through profiles emit one-byte 0x88 destination indices through ES:DI. DI advances by one byte per output. The count is DI_final minus DI_initial. CX is exhausted to zero.

## Size accounting

The component byte count includes all machine code and all embedded direction tables. Caller-provided board memory, output memory, initial register setup, DOS, and caller continuation are external dependencies and must be disclosed. A component is never counted as a complete playable chess program.
