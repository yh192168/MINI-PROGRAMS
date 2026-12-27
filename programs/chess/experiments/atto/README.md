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

## Runtime regression

GitHub Actions assembles both the 272-byte candidate and its 272-byte zero-floor predecessor, then runs `tools/validate_search.py` under Unicorn 2.1.4. The harness rebuilds the candidate and a 274-byte control, checks 3,584 pawn-predicate combinations, compares 20 opening inputs and three two-move sequences, tests the known stopping regression, and runs 100 seeded synthetic positions at depth 3. It checks that the search restores speculative board state and that selected moves are present in an independent generator for the declared reduced rules.

This is differential regression evidence, not a proof of full chess legality, strategic strength, or global minimality. The test uses a DOS interrupt model and the program retains its documented rule omissions.

Run locally from this directory:

```sh
nasm -f bin -w+error -o ATTOCHES.COM AttoChess.asm
nasm -f bin -w+error -o legacy/ATTOCHES-272-zero-floor.COM legacy/AttoChess-272-zero-floor.asm
python3 -m venv .venv
. .venv/bin/activate
python -m pip install unicorn==2.1.4
python tools/validate_search.py
```

## Scope

AttoChess initializes and displays a board, accepts coordinate moves, searches four plies, replies for the computer, and repeats. It intentionally omits castling, en passant, promotion, complete check/checkmate adjudication, and full move validation. It is a reduced-rules playable engine, not a FIDE-complete arbiter or a Guinness-certified record.

Keep this baseline separate from Z80 board-editor experiments. A smaller byte count is meaningful only when the candidate preserves a comparable playable-game contract.