# Connect Four compact selector v1

Input is 17 bytes: little-endian X bitboard (64 bits), little-endian O bitboard (64 bits), then side-to-move byte (0=X, 1=O). Bit index is `column * 7 + row`, with row 0 at the bottom and row 6 reserved as a zero sentinel. Each column's occupied cells must be contiguous from the bottom.

Output is one byte: 0–6 selects the lowest-index non-full column while play is ongoing; 7 means win/draw already ended the game; 8 means malformed input or invalid position.
