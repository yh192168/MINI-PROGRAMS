# DOS 8086 Shogi size experiments

## 2026-12-27 — 299-byte trusted-input interaction prototype

The DOS COM candidate \`shogi_tiny_game.asm\` now assembles to **299 bytes** with
NASM 3.01 for 8086. SHA-256:

\`514634c8c89e0d1dfefb6554c3bbee9b0169d7dd5ed8eb9745cbc4ab88ff9b31\`

GitHub Actions [run 52039732595](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52039732595)
passed. The workflow assembled the binary, ran it under Unicorn, checked two
typed human moves, checked two computer replies, and inspected the resulting
internal board state. The test also exercises Ctrl-C termination.

### Size reductions

- Replaced decimal digit multiplication with 8086 \`AAD\` after parsing two
  ASCII digits.
- Reused the input buffer's CR/LF and static DOS string terminator for the
  computer's move output.
- Used a sign test to combine the empty-square and opponent-piece cases.
- Inlined the compact output routine.
- Reused the already-zeroed high byte of BX when clearing a source square.

### Exact behavior boundary

This is a reduced Shogi-like interaction experiment, not a standard-Shogi
engine. Human moves are trusted rather than validated. Captures disappear;
there are no promotion choices, drops, hands, sliding-piece range, king-safety
checks, checkmate, or repetition handling. The computer chooses the first
available one-step pseudo-legal destination. The result is therefore a
299-byte runnable artifact for this reduced contract, **not** a 299-byte
standard-Shogi game and not a Guinness record claim.

The separate standard-Shogi terminal executable remains 5,232 bytes and is the
smallest verified human-playable standard-rule-oriented profile in this
repository. See \`../terminal/README.md\` and \`../docs/300-byte-target.md\`.
