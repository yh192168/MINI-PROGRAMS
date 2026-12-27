# DOS COM Shogi experiments

These 8086 flat-binary files are size experiments. Their byte counts must be
read together with each program's actual rule and interaction contract.

## 299-byte human-input prototype

- File: \`shogi_tiny_game.asm\`
- Output: DOS COM, 8086, 299 bytes
- Assembler: NASM 3.01, \`nasm -f bin\`
- SHA-256: \`514634c8c89e0d1dfefb6554c3bbee9b0169d7dd5ed8eb9745cbc4ab88ff9b31\`
- CI evidence: [run 52039732595](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52039732595)

Build from the repository root:

\`\`\`sh
nasm -f bin programs/shogi/dos8086/shogi_tiny_game.asm -o shogi-tiny-game.com
\`\`\`

The executable starts from a standard-shaped 9×9 piece arrangement. The human
types four digits for source row, source file, destination row and destination
file. For example, \`6252\` moves from row 6/file 2 to row 5/file 2. The program
then prints a deterministic computer reply. Press Ctrl-C to terminate. It
maintains the board internally and has no companion engine or external board
state.

**Important rule limitations:** this is only a reduced Shogi-like interaction
prototype, not a standard-Shogi game. Human moves are trusted and are not
validated. Captured pieces are discarded, and there are no promotions, drops,
hands, sliding-piece range, king-safety checks, checkmate detection, or
repetition rules. The computer chooses the first available one-step
pseudo-legal destination. The 299-byte result therefore does **not** meet the
standard-Shogi 300-byte objective and must not be presented as a record for
smallest standard-Shogi-playing executable.

The test \`tests/shogi_tiny_game_test.py\` runs two human inputs and checks the
two computer responses and the resulting internal board state under Unicorn.
It verifies this reduced behavior only.

## Other component and prototype sizes

| File | Size | Contract |
|---|---:|---|
| \`shogi_movegen.asm\` | 209 B | Standard-start pseudo-legal board-move generator; not a game |
| \`shogi_ram_movegen.asm\` | 145 B | RAM-input pseudo-legal board-move generator; not a game |
| \`shogi_minimal_game.asm\` | 486 B | Larger reduced-rule interactive prototype; not standard Shogi |
| \`shogi_tiny_game.asm\` | **299 B** | Trusted-input, one-step reduced-rule interaction prototype |

The verified human-playable standard-Shogi terminal baseline remains the separate
5,232-byte freestanding Linux x86-64 executable described in
\`programs/shogi/terminal/README.md\`.
