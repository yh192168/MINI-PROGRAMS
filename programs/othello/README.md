# Othello / Reversi

Status: reference engine plus independently tested tiny candidates. The initial Linux text-protocol ELF measured 1,000 bytes. This is not a smallest-program record.

## Minimum-size track

A compact binary-protocol candidate removes the 64-character ASCII parser and coordinate formatter:

- Input: 16 bytes, two little-endian 64-bit bitboards; first is side-to-move, second is opponent.
- Output: one byte: 0–63 is the lowest-index legal square, 64 is PASS, 65 is END.
- Runtime: Linux x86-64 syscalls only; static ELF, no libc or dynamic loader.
- Rules: all eight directions, forced pass, and terminal detection.
- Move policy: deterministic lowest-index legal move.

The candidate is tested against an independent Python rules oracle over deterministic random games. Its measured size and hash will be published only after CI builds and verifies this exact revision.

The earlier 1,000-byte ASCII protocol remains a compatibility baseline. It accepts 64 board characters and a side character, and returns coordinates/PASS/END.

## Shogi comparison

The Shogi project's 145-byte DOS COM image is a pseudo-legal move generator with a caller-supplied board, not a complete playable game. The Othello candidate is a different ISA, executable format, protocol, and behavior contract. We will pursue a comparable tiny profile, but will not call byte counts equivalent until the rules and execution assumptions are aligned.

See [SPEC.md](SPEC.md), [SPEC-BINARY.md](SPEC-BINARY.md), [the shared baseline table](../bench/BASELINES.md), and [the series register](../ideas.md).
