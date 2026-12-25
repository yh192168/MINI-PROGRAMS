# Pong — minimum computer game project

Status: deterministic kernel and complete POSIX terminal game, with first optimized executable candidate.

Pong is the first interactive computer-game project: two paddles, a moving ball, wall and paddle collisions, scoring, a computer-controlled opponent, and a win condition. Its rules/physics kernel is separated from terminal rendering and keyboard input so both costs can be measured.

Profiles:
1. Game kernel: deterministic state transition and collision rules.
2. Complete terminal game: keyboard input, display, real-time loop, CPU paddle, score, and game end.
3. Tiny platform build: assembly or minimal executable format implementing the same complete-game behavior contract.

The first size candidate builds the existing full terminal game using the same size-oriented flags as Othello and Chess. This is a compiler/linker baseline, not yet a bespoke minimum-byte implementation. The executable targets POSIX terminals and relies on the host terminal/termios APIs.

Prior art includes author-published 510-byte Flash Pong and a 928-byte Atari 2600 Pong ROM. They use different platforms and interfaces and are not directly comparable by file size alone.
