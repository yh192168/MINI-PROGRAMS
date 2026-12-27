# Z80 compact square-symbol input

Two related experimental board-editor images exist:

- **40 B**: smallest form when the Spectrum keyboard decoder is already in L/C alpha mode and Caps Lock is off.
- **48 B**: explicitly clears the BASIC K-mode flag and Caps Lock flag before accepting keys. This is the safer launch profile.

Neither image is a chess game or a record candidate. Both read two square symbols, move a byte in a preloaded RAM board, display the board, and repeat. Neither has a starting-position initializer, chess legality, turns, special moves, or a computer opponent.

## Square encoding

The board occupies 72 bytes at address 0x9000: eight ASCII square characters followed by carriage return for each rank. An empty square is a period.

A square at rank index r and file index f is encoded as:

    offset = 9*r + f                 (r=0..7, f=0..7)
    key    = ASCII(33 + offset)

Enter the source square's key, then the destination square's key. The program adds 0xDF (minus 33) to each ASCII value and uses the result as the RAM-board offset.

Examples:

| Chess square | Board offset | Input symbol | Keyboard action |
|---|---:|---|---|
| a1 | 0 | ! | Symbol Shift + 1 |
| e2 | 13 | . | Symbol Shift + M |
| e4 | 31 | @ | Symbol Shift + 2 |
| h8 | 70 | g | G (unshifted) |

For e2e4, the two symbols are .@.

The seven carriage-return positions are offsets 8, 17, 26, 35, 44, 53 and 62. Their corresponding ASCII values (41, 50, 59, 68, 77, 86 and 95) are not valid square inputs.

The 64 square characters use ASCII values 33–103, excluding those seven row-separator values. The Spectrum 48K ROM key tables provide these codes:
- Digit-key Symbol Shift combinations provide punctuation such as !, @, #, $, %, &, apostrophe and left parenthesis.
- Letter-key Symbol Shift combinations provide symbols such as *, +, comma, minus, period, slash, colon, less-than, equals, greater-than, question mark, up-arrow and pound sign.
- Caps Shift plus a letter produces uppercase A–Z; unshifted letters produce lowercase.
- The characters [, backslash and ] are Extended-mode characters. Enter Extended mode with both shift keys together, then press Y, D or U respectively. This is needed only for those three square symbols.

The exact ROM key tables are documented in the [Spectrum ROM disassembly](https://skoolkit.ca/disassemblies/rom/hex/asm/0205.html). Keyboard decoding and the K-mode / Caps Lock flags are described in the [K_DECODE routine](https://skoolkit.ca/disassemblies/rom/asm/819.html).

## 40-byte profile

File: programs/chess/experiments/z80/text-loop-40.asm.

The 40-byte profile does not modify the keyboard mode flags. It requires:
- the Spectrum keyboard decoder to be in L/C alpha mode, not K keyword mode;
- Caps Lock to be off;
- normal Spectrum maskable interrupts enabled, so the ROM keyboard scan updates LAST_K.

It polls LAST_K at decimal address 23560, prints through ROM RST 16, moves the selected board byte, and repeats.

## 48-byte safe-mode profile

File: programs/chess/experiments/z80/text-loop-48.asm.

The 48-byte profile prepends two indexed-bit instructions:
- RES 3,(IY+1): clear the K-mode bit in FLAGS;
- RES 3,(IY+48): clear the Caps Lock bit in FLAGS2.

On a standard ZX Spectrum 48K BASIC environment, IY points at 0x5C3A. These locations are FLAGS at 0x5C3B and FLAGS2 at 0x5C6A. The 48-byte profile clears both bits before displaying the board and polling LAST_K. It does not alter the Extended-mode flow used for [, backslash and ].

## Runtime dependencies and preconditions

- Computer: Sinclair ZX Spectrum 48K and its Z80 ROM environment.
- Load address: decimal 30000. Start from BASIC with RANDOMIZE USR 30000.
- Input: Spectrum ROM interrupt keyboard scanner; LAST_K at decimal 23560.
- Output: Spectrum ROM PRINT-A routine at RST 16.
- IY: standard ROM system-variable base 0x5C3A for the 48-byte profile.
- Interrupts: normal maskable interrupts remain enabled.
- RAM: a preloaded 72-byte ASCII board at 0x9000..0x9047.

The 72-byte board and Spectrum ROM services are not inside either binary. The current tests seed that board externally. Thus neither byte count is a self-contained game package.

## Emulator verification

The 40-byte and 48-byte C harnesses test all 64×64 = 4,096 source/destination pairs with delayed key delivery. They compare both 72-character board renderings and the final 72-byte RAM buffer. The 48-byte harness starts with K mode and Caps Lock set, then verifies that the binary clears both flags before reading its two keys.

The C harnesses provide already-decoded ASCII characters through a mock LAST_K variable. They do not emulate the Spectrum keyboard matrix, shift-key gestures, or the real ROM key-table decoder. A second, independent Python interpreter for the limited instruction subset has been added as verify_square_symbol.py; it cross-checks the same 4,096 state transitions and the 48-byte mode-flag writes. Neither emulator demonstrates actual physical key decoding. The physical mappings above are derived from the ROM key tables.

## Scope limit

This remains a terminal board editor:
- no board initializer or embedded standard starting position;
- no move legality or piece ownership validation;
- no side-to-move or turn enforcement;
- no pawn rules, promotion, castling, en passant, check, mate, stalemate or draw adjudication;
- no computer opponent.

It is a component-size experiment only, not a playable chess game and not a Guinness record candidate. Runtime service dependencies and RAM must be disclosed separately from the flat-binary byte count.
