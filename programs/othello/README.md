# Othello / Reversi

Status: reference rules kernel started. No smallest-program record is claimed.

Build the smallest verifiable Othello program in three separate profiles: a rules kernel, a complete two-player game, and a deterministic computer opponent. The first reference implementation prioritizes clarity and correctness over size.

The initial implementation uses two 64-bit bitboards, detects legal placements in all eight directions, flips all bracketed discs, handles forced passes and terminal positions, and provides a deterministic first-legal-move policy as a deliberately weak opponent.

Next experiments: compare an 8×8 byte board, two bitboards, and packed 2-bit squares; measure C/freestanding, DOS COM x86, and Z80 flat binaries; then optimize the deterministic legal-move chooser.

No reliable, directly comparable smallest-Othello executable size was established in the initial research pass. This is not proof that no prior project or record exists.
