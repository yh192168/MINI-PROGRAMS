# Chess DOS COM behavior contracts

## Profile A — complete terminal game

A candidate may claim this profile only after it:

- starts from a standard chess initial position;
- accepts a human coordinate move repeatedly;
- rejects moves that are illegal under the published rules;
- updates all board state correctly;
- generates and applies a legal computer reply;
- ends correctly on checkmate or stalemate if those outcomes are claimed;
- displays the board using plain terminal text;
- runs as a standalone DOS COM file without an uncounted chess engine.

A reduced-rules game is permitted as a research profile, but every omitted feature must be disclosed. The engine must not claim full FIDE rules unless it implements them.

## Profile B — compact component

Each component candidate has its own exact contract. At minimum, document:

- whether it is a complete COM file, callable routine, inline fragment, or fall-through payload;
- board representation and memory address;
- piece encoding and side-to-move encoding;
- input/output registers and memory;
- processor and execution-mode assumptions;
- whether movement is pseudo-legal or fully legal;
- treatment of check, captures, castling, en passant, promotions, and terminal positions;
- any guaranteed preconditions.

A component is never counted as a complete playable chess program.

## Size accounting

The primary measurement is the exact byte length of the complete COM file. The count includes every byte loaded from the file, including embedded tables and data. It excludes DOS itself and other platform services only because those are declared external runtime dependencies. No uncounted code fragment, register setup, helper program, or external chess engine may be required.
