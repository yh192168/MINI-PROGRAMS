# Chess DOS COM behavior contracts

## Profile A — standalone reduced-rules terminal game

Candidate: reduced_game.asm.

- Format: standalone DOS COM raw binary, loaded at 0100h.
- CPU: Intel 8086 real mode.
- Human controls White; computer controls Black.
- Input: four coordinate characters such as e2e3; q exits.
- Output: ASCII board and move text through DOS INT 21h.
- The human move is checked against the current side's pseudo-legal move list.
- The computer chooses the first pseudo-legal move in deterministic board-scan order.
- Board updates and captures are applied; capturing the opposing king ends the game.
- If the computer finds no pseudo-legal move, the program ends the game.

This is a reduced-rules variant and must not be called a complete FIDE chess engine. It omits:
- check and check evasion;
- self-check and pin filtering;
- castling;
- pawn double-step;
- promotion;
- en passant;
- repetition and draw adjudication.

It therefore permits moves that would be illegal under standard chess when they expose the king or leave the king in check. The AI is not a search engine.

The verified COM file is 1,074 bytes including code, strings, direction tables, and initial-position data. The 256-byte runtime board buffer is allocated in the DOS COM segment and is not stored as a board image in the file. DOS INT 21h is an external platform service.

## Profile B — move-generation components

A component is not a playable game. Each component documents exact input registers, board layout, output format, clobbers, and omitted rules.

### Signed-piece board format

- Board base: DS:1000h; size 256 bytes.
- 0 means empty.
- Negative signed values -1..-6 represent pieces belonging to the moving side.
- Positive signed values +1..+6 represent opponent pieces.
- 0x80 is a sentinel in all invalid 0x88 cells and offsets 80h..FFh.
- DS=ES and DF=0.
- BP is the source square in 0x88 format.
- BX=1000h.
- DI points to an output byte buffer.
- Destination squares are one-byte 0x88 indices.

### 96-byte shared-bundle profile

The 96-byte candidate contains:
- a shared knight/king leaper kernel;
- a shared bishop/rook/queen ray kernel;
- a pawn kernel with movement direction supplied in DH;
- all direction tables.

Entry points are at offsets 0 (leaper), 15 (ray), and 43 (pawn). The board and registers are caller-provided. The original oracle harness was corrected to encode/decode signed bytes. NASM default and -Ox images are byte-identical and 7,448 independent tests across seven piece profiles passed; SHA-256 3b13dc478424bd819a8ce54210b36d8b7216e07c9a957f6c5fd678aee44b5718.

### 91-byte shared-bundle profile

The 91-byte candidate uses the same signed-piece board and table layout. The pawn kernel distinguishes the first forward step from later diagonal captures by the CX loop count and uses signed comparison to reject friendly pieces. It is a callable pseudo-legal move-generation bundle, not a full game. NASM default and -Ox images are byte-identical and 7,448 independent tests across seven piece profiles passed; SHA-256 2565b7cf43df0c9e868d36f932d0c7c45b5958c8cc059539338c73c0556e386a.

## Size accounting

A component's reported byte count includes all executable instructions and embedded tables in that image. Caller-provided board memory, output buffers, register initialization, callers, DOS, and caller continuation code are external requirements and must be stated. A preloaded-register fragment or inline fall-through image is not a standalone COM file.

## Verification

For each DOS image:
- assemble with NASM default and -Ox;
- compare the files byte-for-byte;
- measure the entire raw image;
- record SHA-256;
- run the exact bytes in an independent 16-bit x86 emulator;
- compare outputs against a separately implemented oracle.

The standalone game must separately pass multi-turn input, valid/invalid move handling, board updates, computer replies, and quit behavior under its declared reduced-rules contract.


GitHub Actions run 52044629954 verified both signed-board bundles, including complete byte-count checks, default/-Ox byte equality, and independent emulator tests.
