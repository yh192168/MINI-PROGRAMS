# Othello / Reversi

Status: readable reference engine plus independent bitboard candidates. No smallest-program record is claimed.

The reference implementation prioritizes clarity and correctness. It uses two 64-bit bitboards, checks all eight directions, applies every bracketed flip, handles forced passes and terminal positions, and exposes a deterministic first-legal-move policy.

The tiny candidate uses masked shifts and bounded propagation along all eight rays to calculate legal placements, then returns the lowest-index legal square. It does not duplicate the full state-transition API; the protocol contract only asks for a legal next move or PASS/END.

Two executable profiles are measured:
- `othello-tiny-libc`: normal Linux x86-64 executable using the C runtime and standard I/O.
- `othello-linux-x86_64`: freestanding Linux x86-64 ELF using direct `read`/`write`/`exit` syscalls and a custom single RX load segment.

Both tiny executables are checked against an independent Python rules oracle over deterministic random games. The test suite covers legal move choice, forced passes, and terminal positions (737 positions in the fixed seed set).

Next experiments: compare byte-board scanning, two bitboards, packed 2-bit squares, 16-bit directional kernels, and x86-64 assembly. Then reduce the ELF header/loader overhead and port the core to DOS COM and Z80.

No directly comparable smallest-Othello executable size has yet been established. This is not proof that no prior project or record exists.
