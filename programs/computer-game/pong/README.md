# Pong — minimum computer-game project

Status: deterministic reference kernel plus a freestanding Linux x86-64 terminal build.

The game keeps its full interaction contract: a 40×20 playing field, player and CPU paddles, ball movement, wall and paddle collisions, scoring, CPU movement, a first-to-five win condition, keyboard input, and terminal rendering.

The tiny terminal frontend uses direct Linux x86-64 syscalls for terminal mode changes (`ioctl`), input (`read`), output (`write`), timing (`nanosleep`), and exit. It does not link the C library or use a runtime package manager. Terminal control is provided by the Linux TTY driver; a PTY smoke test verifies input, exit, and cursor restoration.

The readable POSIX reference frontend remains as a comparison implementation. The tiny executable is measured separately from the game kernel and must pass deterministic kernel tests plus the PTY integration test.

This is a Linux terminal game profile, not a platform-independent ROM. Next optimization targets are the state structure, terminal output, syscall count, and game-kernel branches, followed by a comparison with DOS/flat-binary implementations.
