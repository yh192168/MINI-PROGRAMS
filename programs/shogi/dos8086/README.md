# DOS COM Shogi experiments

These 8086 flat-binary files are size experiments. Their byte counts must be
read together with each program's actual rule and interaction contract.

## 293-byte human-input prototype

- File: \`shogi_tiny_game_v2.asm\`
- Output: DOS COM, 8086, **293 bytes**
- Assembler: NASM 3.01, \`nasm -f bin\` (also 295 bytes with \`-Ox\`)
- SHA-256: \`29f577f1e8eaf15d0ea9278cbcbe82e4c7964b1e917daec97476c75c4beef07f\`
- CI evidence: [run 52040337880](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52040337880)

Build from the repository root:

\`\`\`sh
nasm -f bin programs/shogi/dos8086/shogi_tiny_game_v2.asm -o shogi-tiny-game-v2.com
\`\`\`

This candidate includes the fall-through initialization from v2 and stores
the signed direction offset in DI. A single `lea bx,[bp+di]` replaces the
previous `xchg` + `mov` + `add` sequence, saving another two bytes. Both
`nasm -f bin` and `nasm -Ox -f bin` produce 293-byte files.

The human types four digits for source row, source file, destination row and
destination file. For example, \`6252\` moves from row 6/file 2 to row 5/file 2.
The program then prints a deterministic computer reply. Press Ctrl-C to
terminate. It maintains the board internally and has no companion engine or
external board state.

**Important rule limitations:** this is only a reduced Shogi-like interaction
prototype, not a standard-Shogi game. Human moves are trusted and are not
validated. Captured pieces are discarded, and there are no promotions, drops,
hands, sliding-piece range, king-safety checks, checkmate detection, or
repetition rules. The computer chooses the first available one-step
pseudo-legal destination. The 293-byte result therefore does **not** meet the
standard-Shogi 300-byte objective and must not be presented as a record for
smallest standard-Shogi-playing executable.

The tests \`tests/shogi_tiny_game_v2_test.py\` and the original
\`tests/shogi_tiny_game_test.py\` execute the measured binaries under Unicorn,
check two human inputs, check two deterministic replies, and inspect the
resulting internal board state. The tests exercise this reduced behavior only.

## Historical 295-byte v2 and 299-byte v1 prototypes

- File: \`shogi_tiny_game.asm\`
- Size: 299 bytes
- SHA-256: \`514634c8c89e0d1dfefb6554c3bbee9b0169d7dd5ed8eb9745cbc4ab88ff9b31\`
- It calls a separate initialization routine; v2 removes that call/return
  overhead without changing the tested behavior.

## Other component and prototype sizes

| File | Size | Contract |
|---|---:|---|
| \`shogi_movegen.asm\` | 209 B | Standard-start pseudo-legal board-move generator; not a game |
| \`shogi_ram_movegen.asm\` | 145 B | RAM-input pseudo-legal board-move generator; not a game |
| \`shogi_minimal_game.asm\` | 486 B | Larger reduced-rule interactive prototype; not standard Shogi |
| \`shogi_tiny_game.asm\` | 299 B | Trusted-input, one-step reduced-rule interaction prototype |
| \`shogi_tiny_game_v2.asm\` | **295 B** | Same reduced interaction contract; initialization falls through from entry |

The verified human-playable standard-rule-oriented terminal baseline remains
the separate 5,216-byte freestanding Linux x86-64 executable described in
\`programs/shogi/terminal/README.md\`.
