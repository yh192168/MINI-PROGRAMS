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

## Profile B — component: 8086 knight pseudo-legal destinations

Candidate source: knight_moves.asm.

Input contract:

- BP: source square in 0x88 mailbox form, on-board.
- DI: output-buffer offset with capacity for eight 16-bit words.
- DS=ES.
- DF=0.
- DS:1000h points to a 128-byte 0x88 board.
- Cell encoding is normalized to the moving side: 0=empty, 1=friendly, 2=enemy.

Output contract:

- Each emitted word is a destination square index in 0x88 format.
- Friendly-occupied and off-board destinations are omitted.
- Empty squares and enemy-occupied squares are emitted.
- DI advances by two bytes per emitted destination; the result count is the DI increase divided by two.
- CX is exhausted to zero.

The routine clobbers AX, BX, SI, CX, and flags. BP is preserved. It does not verify that the source square contains a knight and does not check king safety, pins, check, or any other piece type. It is a pseudo-legal component, not a standalone chess executable.

## Size accounting

The component byte count includes all machine code and its embedded direction table. The caller-provided board, output memory, register setup, DOS, and caller are external dependencies and must be disclosed. A component is never counted as a complete playable chess program.

## Additional profiles

Future pawn, king, rook, bishop, queen, check-detection, and full-game routines must receive separate behavior contracts and tests. They may share code only when the shared code is included in the measured complete executable or the caller contract explicitly identifies the external routine.
