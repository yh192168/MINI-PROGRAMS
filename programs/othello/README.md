# Othello / Reversi

Status: readable reference engine plus independently tested bitboard candidates. First freestanding Linux ELF: 1,000 bytes. No smallest-program record is claimed.

The reference implementation prioritizes clarity and correctness. It uses two 64-bit bitboards, checks all eight directions, applies every bracketed flip, handles forced passes and terminal positions, and exposes a deterministic first-legal-move policy.

The tiny candidate uses masked shifts and bounded propagation along all eight rays to calculate legal placements, then returns the lowest-index legal square. It does not duplicate the full state-transition API; the protocol contract only asks for a legal next move or PASS/END.

The first GitHub Actions measurement is recorded below. The 1,000-byte result is a move selector for a supplied position, not a complete interactive game.

| Candidate | Bytes | SHA-256 |
|---|---:|---|
| Freestanding Linux x86-64 ELF | **1,000** | `a7dba9c91aad64357550a2bbab638dea5cdab81d41bec8e5c0559b737cd3f6ba` |
| Dynamic ELF using C runtime | 14,336 | `81b158d0319ac0baf1a0c20964c7a2b12113ccfde925cb0ab8a8409975fd77a5` |

Full compiler flags, executable formats, scope, and cross-project baselines: [programs/bench/BASELINES.md](../bench/BASELINES.md).

Both tiny executables are checked against an independent Python rules oracle over deterministic random games. The test suite covers legal move choice, forced passes, and terminal positions (737 positions in the fixed seed set).

Next experiments: compare byte-board scanning, two bitboards, packed 2-bit squares, 16-bit directional kernels, and x86-64 assembly. Then reduce the ELF header/loader overhead and port the core to DOS COM and Z80.

No directly comparable smallest-Othello executable size has yet been established. This is not proof that no prior project or record exists.
