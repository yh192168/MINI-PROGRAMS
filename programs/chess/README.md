# Chess

Status: readable 0x88 reference engine; verified 3,536-byte freestanding Linux x86-64 candidate; primary size-minimization direction: **16-bit DOS COM / 8086 assembly**.

The reference engine implements orthodox movement, captures, check detection, legal-move filtering, castling, en passant, all four promotion choices, checkmate, stalemate, FEN input, and UCI coordinate output. The deterministic opponent selects the first legal move in generation order.

## Primary size target

The Linux ELF is retained as a correctness and measurement baseline, but it is no longer the primary minimum-size target. The active target is a flat DOS COM executable written in 8086 assembly with NASM. The COM image avoids ELF/PE/MZ headers, C runtime startup, a dynamic loader, and linker metadata.

See the [DOS 8086 development plan](dos8086/README.md) and [behavior contract](dos8086/SPEC.md).

The 100-byte aspiration is tracked separately from a complete playable game. A component, caller-prepared fragment, or move generator that omits chess rules must not be described as a complete game. The complete-game binary must start independently under its declared DOS runtime, accept human moves, generate computer replies, and pass its declared rule tests.

Published prior-art comparison points include a 352-byte DOS COM implementation with restricted rules, 455 bytes for a simplified DOS version, 583 bytes for a full-FIDE-rules DOS version, and a separate 779-byte full-movement implementation. These figures are external references, not measurements or Guinness certifications for this repository. Exact scope differences matter.

## Existing Linux reference candidate

| Candidate | Complete ELF bytes | Compiler flags |
|---|---:|---|
| Freestanding FEN → legal UCI | 3,536 | GCC 15.2.0, -Oz -flto -fno-ipa-cp, CHESS_TINY_PROFILE |

The complete loadable ELF image is counted, including its ELF header and program header. The executable uses only Linux x86-64 read/write/exit syscalls, with no C library, dynamic loader, or undefined external symbols. It returns the first legal move; it does not search for a strategically strong move.

## Existing correctness reference

The readable C reference implements orthodox movement, captures, check detection, legal move filtering, castling, en passant, all four promotion choices, checkmate, and stalemate. The reference tests include initial-position perft depth 4 (197,281 nodes), Kiwipete perft depth 3 (97,862 nodes), and special-rule checks.

## Measurement policy

Every candidate records the exact platform, executable format, complete byte count, assembler/compiler version, build flags, SHA-256, runtime dependencies, input/output contract, and tested feature set. A source fragment is not measured as a standalone executable. A successful build is not proof of correctness. Guinness application, title approval, evidence review, and certification are distinct stages.

## Build and test

From the repository root:

```sh
make -C programs chess-build
make -C programs test
make -C programs size
make -C programs/chess/terminal size
```

The Linux terminal profile is a text-only fallback/reference build. The active work for minimum executable size is documented under dos8086/.
