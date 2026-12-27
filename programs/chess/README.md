# Chess

Status: readable orthodox 0x88 reference engine, verified 3,536-byte freestanding Linux x86-64 FEN-to-UCI candidate, and an active DOS 8086 assembly minimization track.

The reference engine implements orthodox movement, captures, check detection, legal-move filtering, castling, en passant, all four promotion choices, checkmate, stalemate, FEN input, and UCI coordinate output. Its deterministic opponent selects the first legal move in generation order. Repetition and complete draw adjudication remain out of scope.

## Primary size-minimization platform

The primary minimum-size direction is a flat 16-bit DOS COM binary assembled directly by NASM. It avoids ELF/MZ headers, dynamic loading, C runtime startup, and linker-generated metadata. DOS itself and its interrupt services are external runtime dependencies and are disclosed.

See the [DOS 8086 development plan](dos8086/README.md), [behavior contracts](dos8086/SPEC.md), and [optimization log](dos8086/optimization-log.md).

## Verified DOS 8086 components

These are component measurements, not complete playable-game sizes.

| Candidate | Bytes | Verification |
|---|---:|---|
| Knight pseudo-legal generator, standard registers | 35 | 1,064 independent 8086 cases |
| Knight generator, registers preloaded | 27 | 1,064 cases |
| Knight generator, sentinel-padded board | 31 | 1,064 cases |
| Knight generator, preloaded sentinel board | 23 | 1,064 cases |
| Knight inline fall-through fragment | **22** | 1,064 cases; not callable or standalone |
| Shared knight/king kernel, explicit bounds | 35 | 2,128 cases |
| Shared knight/king kernel, sentinel border | 31 | 2,128 cases |
| Shared bishop/rook/queen ray kernel | 36 | 3,192 cases |

All verified candidates include their embedded direction tables in their reported bytes. NASM default and -Ox outputs were compared byte-for-byte. Tests execute the exact raw machine code in Unicorn's 16-bit x86 mode against independent move-generation oracles.

The 22-byte candidate is an inline fragment with preloaded registers and a caller-supplied continuation, not a standalone chess executable. The shared kernels are pseudo-legal move-generation components: they do not perform full king-safety, check, pin, or match adjudication.

## Experimental combined move generator

Two combined binary bundles now pass NASM and independent 8086-emulator CI. The **87-byte** image has separate white/black pawn tables; the smaller **83-byte** image shares one pawn table and takes direction from a preloaded register. Both define seven caller-selected move classes: knight, king, bishop, rook, queen, white pawn, and black pawn. Each passed 7,448 independent tests (1,064 per profile), and NASM default and -Ox outputs were byte-identical.

Its pawn behavior is limited to one-square pushes and diagonal captures. The bundle omits castling, pawn double-step, promotion, en passant, check legality, pins, king safety, user input, board rendering, and a standalone program entry point. Even after passing CI, it will be a move-generation bundle rather than a complete playable game.

An additional **96-byte signed-piece-board bundle** is being tested. Its single board byte represents both piece type and ownership: negative values are the moving side's pieces, positive values are the opponent's, zero is empty, and 0x80 marks sentinel squares. This eliminates the separate occupancy map and is a better integration basis for a complete game. It is not yet CI-verified.

## Existing Linux reference candidate

| Candidate | Complete ELF bytes | Compiler flags |
|---|---:|---|
| Freestanding FEN → legal UCI | **3,536** | GCC 15.2.0, -Oz -flto -fno-ipa-cp, CHESS_TINY_PROFILE |

The complete loadable ELF image is counted, including its ELF header and program header. It uses only Linux x86-64 read/write/exit syscalls, with no C library, dynamic loader, or undefined external symbols. It returns the first legal move and does not search for a strategically strong move.

The separate text-only Linux human-vs-computer terminal profile is a reference build, not the primary size target. See [terminal profile](terminal/README.md).

## Verification and measurement policy

Every candidate must record the executable format, complete byte count, CPU/platform assumptions, assembler/compiler version, flags, SHA-256, runtime dependencies, input/output contract, and tested feature set. A source fragment, caller-prepared payload, or code with an external continuation is never described as a standalone executable. A move generator is never described as a playable chess game.

The readable C reference tests include initial-position perft depth 4 (197,281 nodes), Kiwipete perft depth 3 (97,862 nodes), castling, en passant, all four promotions, checkmate, and stalemate.

Guinness application, title approval, evidence review, and certification are separate stages. No Guinness title has been approved and no record has been certified.

## Build and test

From the repository root:

```sh
make -C programs chess-build
make -C programs test
make -C programs size
make -C programs/chess/terminal size
sh programs/chess/dos8086/build-knight.sh
sh programs/chess/dos8086/build-leaper.sh
sh programs/chess/dos8086/build-ray.sh
sh programs/chess/dos8086/build-movegen-bundle.sh
```

The DOS build scripts assemble default and -Ox outputs, compare the binaries, run the independent tests, and report complete component sizes and SHA-256 hashes.
