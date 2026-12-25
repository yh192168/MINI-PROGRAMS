# Pong — minimum computer-game project

Status: deterministic reference kernel plus a complete **1,728-byte freestanding Linux x86-64 terminal game**.

The game keeps its full interaction contract: a 40×20 playing field, player and CPU paddles, ball movement, wall and paddle collisions, scoring, CPU movement, a first-to-five win condition, keyboard input, and terminal rendering.

The tiny terminal frontend uses direct Linux x86-64 syscalls for terminal mode changes (`ioctl`), input (`read`), output (`write`), timing (`nanosleep`), and exit. It does not link the C library or use a runtime package manager. Terminal control is provided by the Linux TTY driver; the PTY smoke test verifies keyboard input, exit, score rendering, and cursor restoration.

| Candidate | Bytes | Runtime |
|---|---:|---|
| Freestanding terminal game | **1,728** | Static Linux x86-64 ELF; kernel syscalls |
| Dynamic POSIX terminal game | 14,456 | glibc + POSIX terminal APIs |

The readable POSIX frontend and deterministic kernel remain as comparison implementations. The game-kernel tests and PTY integration test are separate checks. The executable is a Linux terminal game, not a platform-independent ROM or bare-metal image.

Next optimization targets are the state structure, terminal output, syscall count, and game-kernel branches, followed by a DOS/flat-binary comparison. The 1,728-byte value is a reproduced engineering baseline, not a Guinness record.
