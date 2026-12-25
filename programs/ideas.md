# Ideas for the minimum-size series

The series should include recognizable games and small general-purpose programs. Every candidate needs a sharply defined scope before byte counts are compared.

## Board and tabletop games

| Candidate | Why it is interesting | Effort |
|---|---|---|
| Othello | 8×8 board, eight-direction flips, compact bitboard experiments | Medium |
| Chess | Strong prior art and clear legal-move rules; castling and en passant add complexity | High |
| Shogi | Original project; drops, promotion, and repetition create a distinctive challenge | Very high |
| Tic-Tac-Toe | Extremely small complete-game baseline | Very low |
| Nim | Tiny state and perfect-play strategy | Very low |
| Connect Four | Bitboards and fast win detection | Low–medium |
| Gomoku | Simple placement rules with a larger board and win detection | Low |
| Checkers / Draughts | Multi-jump captures and promotion | Medium |

## Computer games

| Candidate | Why it is interesting | Effort |
|---|---|---|
| Pong | Minimal real-time loop, collision, controls, and score; best first arcade project | Medium |
| Snake | Compact grid, movement, food, collision, and growth | Low–medium |
| Breakout | Paddle, ball physics, brick map, collision, and win state | Medium |
| Tetris | Compact board representation but many rotation/collision edge cases | Medium–high |
| 2048 | Small state machine, merge rules, random tile spawning, and score | Low–medium |
| Minesweeper | Compact grid and neighbor counts; flood fill and input rules | Low–medium |
| Space Invaders-style shooter | Simple game loop and sprite collisions; graphics/runtime may dominate | Medium |
| Tiny Ski / endless runner | Very small loop and collision model | Low–medium |

## Non-game programs

| Candidate | What can be minimized |
|---|---|
| Brainfuck interpreter | Interpreter core, then I/O and EOF behavior |
| Forth-like virtual machine | Stack machine and a deliberately small instruction set |
| JSON parser | Strict subset first, then full JSON grammar |
| CSV parser | Streaming parser with quoted-field handling |
| Base64 codec | Encoder, decoder, and command-line interface as separate profiles |
| CRC-32 / SHA-256 | Fixed algorithms with published test vectors |
| LZ-style compressor | Decoder-only, encoder-only, and round-trip profiles |
| Calculator | Integer-only, then operator precedence and expression parsing |
| Regex engine | Carefully specified regular-expression subset |
| Tiny HTTP server | Platform-specific system-call version with protocol limits |
| CHIP-8 emulator | CPU core, input, timers, and framebuffer as separate size profiles |
| Cellular automaton | Conway's Life with fixed board, then selectable size and boundaries |

## Suggested order

1. Othello and Tic-Tac-Toe: compact board-game comparison.
2. Pong and Snake: genuinely interactive computer-game category.
3. Chess and Shogi: difficult legal-move engines with published prior art.
4. Nim, Connect Four, and 2048: compact algorithms and data-layout experiments.
5. Interpreters, codecs, parsers, emulators, and cellular automata: expand beyond games.

This order is an engineering recommendation, not a claim about historical records. A record attempt must use a defined title and comparable evidence.
