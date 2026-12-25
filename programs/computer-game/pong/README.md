# Pong — minimum computer game project

Status: deterministic game kernel started. No smallest-game result is claimed.

Pong is the first interactive computer-game project: two paddles, a moving ball, wall and paddle collisions, scoring, a computer-controlled opponent, and a win condition. Its rules/physics kernel is separated from terminal rendering and keyboard input so both costs can be measured.

Profiles:
1. Game kernel: deterministic state transition and collision rules.
2. Complete terminal game: keyboard input, display, real-time loop, CPU paddle, score, and game end.
3. Tiny platform build: assembly or minimal executable format implementing the same behavior contract.

Prior art includes author-published 510-byte Flash Pong and a 928-byte Atari 2600 Pong ROM. They use different platforms and interfaces and are not comparable by file size alone.
