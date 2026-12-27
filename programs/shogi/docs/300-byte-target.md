# Historical 300-byte target: human-playable Shogi executable

## Current objective

**Historical target (superseded 2026-12-27): 300 bytes for one runnable executable that lets a human play Shogi against the computer.** The 100-byte DOS COM move-selector component documented in [100-byte-target.md](100-byte-target.md) is a separate component experiment, not a playable-game replacement.

This historical target was not achieved and is not a Guinness-approved record. The smallest verified human-playable standard-rule-oriented candidate is the freestanding Linux x86-64 terminal executable at 4,624 bytes on the `shogi-trusted-move-optimization` branch after stripping and removing non-loadable ELF section metadata (192 bytes below the prior 4,816-byte baseline). The earlier 5,264-byte candidate is a USI engine, not the text game.

The DOS COM files measuring 209 bytes and 145 bytes are move-generator experiments only. They do not accept a human move, maintain an entire game, choose a computer reply, or implement all Shogi legality rules. They are not evidence that a 300-byte playable game has been reached.

## Measured 288-byte prototype — reduced rules only

GitHub Actions [run 52041176135](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52041176135)
successfully assembled and emulated the DOS COM candidate.

| Metric | Result |
|---|---|
| Executable | `programs/shogi/dos8086/shogi_tiny_game_v4.asm` |
| Format / CPU | DOS COM, 8086 |
| Assembler | NASM 3.01 |
| Build | `nasm -f bin programs/shogi/dos8086/shogi_tiny_game_v4.asm -o shogi-tiny-game-v4.com` |
| File size | **288 bytes** |
| SHA-256 | `5ccba47c3d01b914533ef136409b58f06868fbda7f9183882ac7e586ef24fd73` |

The v4 build uses file-row text coordinates so the parsed byte order matches
the mailbox square index. This removes the two coordinate byte swaps. It also
uses a direct high-bit occupancy test. Both NASM `-f bin` and `-Ox -f bin`
produce the same 288-byte file. The test enters two human moves, checks the two deterministic
computer replies, and verifies that both sides' moves are reflected in the
internal board. It also tests Ctrl-C termination.

The earlier 299-byte `shogi_tiny_game.asm`, 295-byte
`shogi_tiny_game_v2.asm`, and 293-byte `shogi_tiny_game_v3.asm` are retained
as historical baselines. Later candidates were measured and tested together
in [CI run 52043824001](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52043824001):

| Candidate | Size | Additional input checks |
|---|---:|---|
| v8 | **289 B** | Rejects empty source squares |
| v9 | 303 B | Rejects empty source and friendly-occupied destination |
| v10 | 300 B | Rejects empty source and human attempts to move an opponent-side piece |
| v11 | **299 B** | Same as v10, using a smaller AH-based mode flag |
| v12 | 314 B | Combines all three checks |
| v13 | 307 B | Same three checks, with AH reused for the source piece and colour |

All ordinary and NASM `-Ox` builds had identical sizes and SHA-256 hashes.
Every candidate's interaction test passed. v8 is the smallest with empty-source
rejection; v11 is the smallest with both empty-source and human-side ownership
rejection. v13 is the most complete of these reduced input-check experiments,
but remains 7 bytes above the 300-byte threshold. These are input-sanity
checks, not full Shogi move validation.

This candidate is **not standard Shogi**. It trusts the human's entered moves;
does not implement promotions, drops, hands, captured-piece demotion, sliding
piece range, king-safety checks, checkmate, or repetition; and selects a
one-step pseudo-legal computer move. Captured pieces are discarded. It is a
288-byte runnable experiment for that reduced behavior contract, not a 288-byte
standard-Shogi game. Its byte count must not be used as evidence that the
standard-Shogi 300-byte target has been reached.

Implementation notes and rebuild instructions are in
[`dos8086/README.md`](../dos8086/README.md) and
[`dos8086/DEVELOPMENT-LOG.md`](../dos8086/DEVELOPMENT-LOG.md).

## What the 300 bytes must contain

The measured file must itself contain the executable logic and data required for the declared game. No separate move engine, board-state helper, external data file, remote service, or companion executable may perform game logic on its behalf.

The target interaction is plain text. A graphical interface, mouse support, terminal UI library, and visual decoration are unnecessary. The user should be able to enter a move and receive the computer's reply. A physical Shogi board may be used by the human for reference, but the executable must maintain the game position internally.

The long-term record candidate must support standard Shogi, including:
- the standard 9×9 initial position and all standard pieces;
- ordinary movement and captures;
- promotion and mandatory promotion;
- captured-piece demotion and drops;
- nifu and dead-rank drop restrictions;
- king safety, check evasion, and checkmate;
- uchifuzume.

Repetition and tournament adjudication must be separately specified and tested. The first legal move is an acceptable computer policy; strategic strength is not required.

A reduced-rule experiment may be useful for engineering, but it must be labelled by its actual rule set. It cannot replace the standard-Shogi candidate or be reported as a complete standard-Shogi executable.

## Primary binary-format track

The first target is a flat DOS COM image assembled from x86 code. The current repository already has independently emulated 8086 move-generator candidates, so this gives us a concrete base and a test harness. 80186-compatible encodings may be compared with strict 8086 output, provided the CPU requirement is declared.

Alternative flat-binary environments, including Z80/CP-M-style programs and bare-metal targets, may be compared only when the complete interaction contract is implemented. A smaller CPU or binary format is not automatically smaller after input, output, initialization, and game-state code are included.

Linux ELF remains the verified playable baseline, not the primary 300-byte track. Its headers and system interface create a fixed cost that is disproportionate to this target.

## Measurement rules

For every candidate, record:
- exact byte length of the runnable file;
- executable format, target CPU, OS/loader, and runtime services;
- assembler/compiler and exact version;
- complete build command;
- SHA-256;
- independent tests run against the exact measured binary;
- required RAM and any state passed in by the caller.

A flat binary that assumes a preloaded board, hidden helper code, or a caller-managed move list must be identified as a component, not a standalone game. Runtime dependencies and supplied data must be documented. Source length and compressed archive length are secondary metrics only.

## Development tracks

1. **Playable baseline:** preserve the tested terminal game and its rule implementation; the current branch candidate measures 4,624 bytes, with the earlier 4,816-byte build retained as a historical comparison.
2. **300-byte investigation:** explore a flat executable with direct text input/output, compact board representation, shared movement logic, and a deterministic first-legal-action policy.
3. **Component experiments:** retain the 145-byte and 209-byte move generators as separately measured components; do not compare them as complete games.
4. **Rule verification:** compare every optimized candidate against the C reference and independent test positions. Reject any smaller build that silently accepts illegal moves or loses required Shogi behavior.

## Feasibility and Guinness status

A 300-byte standard-Shogi game is an extremely aggressive target. The 288-byte DOS COM v4 prototype demonstrates that a very small human-input/computer-response loop is possible, but it omits substantial standard rules and is not eligible as a standard-Shogi result. The 289-byte v8 adds empty-source rejection; the 299-byte v11 also rejects human attempts to move opponent-side pieces; and the 307-byte v13 adds rejection of friendly-occupied destinations. The 303-byte v9 separately tests that destination rule. All remain reduced-rule prototypes, not standard Shogi. The 145-byte artifact does only pseudo-legal board-move generation on a caller-supplied board; the 209-byte standard-start generator initializes the board but still does not play a game. The previously published human-playable standard-rule-oriented baseline was 4,816 bytes; the newer branch candidate is 4,624 bytes.

Therefore, 300 bytes is an optimization challenge, not a size estimate or a promise that full standard Shogi will fit. Any reduction of supported rules must be stated, and no reduced-rule result may be presented as a record for standard Shogi.

Guinness World Records must accept the proposed record title and issue its measurement/evidence guidelines before any result is described as an official attempt. The public chess-program byte count is not a directly comparable benchmark unless Guinness confirms the same measurement contract.
