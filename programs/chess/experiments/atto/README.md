# AttoChess 272-byte comparison baseline

This directory preserves the upstream NASM source of AttoChess as a reproducible comparison point for the 100-byte project. The source's full inherited MIT license and copyright notices remain at the top of `AttoChess.asm`.

Upstream: https://github.com/Nicholas-afk/AttoChess
Upstream revision used: current `main` source retrieved 2026-12-27.

## Build and fingerprint

```sh
nasm -f bin -w+error -o ATTOCHES.COM AttoChess.asm
wc -c ATTOCHES.COM
shasum -a 256 AttoChess.asm ATTOCHES.COM
```

Expected executable: **272 bytes**.
Expected source SHA-256: `f35cd48d7621ff73ec1013d17e9b216bf5564e47efd43691cc6a35dd1c15e5bc`.
Expected binary SHA-256: `1e395c1e523f900674add7e86639f248c4658678f08c85b0d6bb2652f5657003`.

## Scope

AttoChess initializes and displays a board, accepts coordinate moves, searches four plies, replies for the computer, and repeats. It intentionally omits castling, en passant, promotion, complete check/checkmate adjudication, and full move validation. It is a reduced-rules playable engine, not a FIDE-complete arbiter or a Guinness-certified record.

Keep this baseline separate from Z80 board-editor experiments. A smaller byte count is meaningful only when the candidate preserves a comparable playable-game contract.