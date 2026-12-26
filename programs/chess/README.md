# Chess

Status: readable 0x88 reference engine plus a verified **3,904-byte freestanding Linux x86-64 executable candidate**.

The reference engine implements orthodox movement, captures, check detection, legal-move filtering, castling, en passant, all four promotion choices, checkmate, stalemate, FEN input, and UCI coordinate output. The opponent selects the first legal move in deterministic generation order. Repetition and complete draw adjudication remain out of scope.

## Current minimum candidate

| Candidate | Complete ELF bytes | Compiler flags | SHA-256 |
|---|---:|---|---|
| **Freestanding FEN → UCI, stripped ELF** | **3,904** | GCC 15.2.0, `-Oz -flto`, `CHESS_TINY_PROFILE` | `037b0c839f333f1fc01944443de9a0c35dc1da87256b3339b74928bd7eaa1d94` |
| `-Os -flto`, stripped ELF | 3,968 | GCC 15.2.0 | `e5e4dcb481c5cce36bb0cd80196c8c2de394d9c40e20f989f52784606bb549e6` |
| `-Oz`, no switch-conversion, stripped ELF | 3,936 | GCC 15.2.0 | `e4a93dae7dd29bac0a0983d43007ad046f8598d7399086eb296b72706557c8da` |
| `-Oz`, no small-function inlining, stripped ELF | 3,904 | GCC 15.2.0 | `9153c7533c9e90be5fe922d68446e18c0a866d91edf8532f03deca514bb14f06` |

All values count the **complete loadable ELF image**, including its ELF header and program header. The post-link minimizer removes the unused ELF section-header table while retaining the single `PT_LOAD` segment required by the Linux loader. It does not remove program code or data.

The selected 3,904-byte image is 216 bytes (5.24%) smaller than the previous 4,120-byte `-Oz` ELF before section-header removal, and 280 bytes (6.69%) smaller than the older 4,184-byte candidate.

## Runtime and implementation

The executable uses only Linux x86-64 `read`, `write`, and `exit` syscalls. It is statically linked with no C library, dynamic loader, or undefined external symbols. Its input FEN is read into a bounded 256-byte buffer and parsed in place by the compact CLI profile. The readable reference API keeps the const-input, atomic-parse behavior and its external-argument guards; the tiny profile omits checks that are unreachable through its fixed CLI call path.

The optimized build is not a separate chess implementation: it shares the reference move-generation code. The deterministic opponent returns the first legal UCI move. It does not search for a strategically strong move.

## Verification

GitHub Actions run [#51889438033](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51889438033) passed the reference engine tests and all four size variants. The tiny executable was compared with the reference over **8 valid FEN positions**, including en passant, and both programs rejected **7 invalid FEN inputs**. Each compact variant passed the protocol comparison and had no undefined external symbols.

The reference suite includes:
- initial-position perft depth 4: 197,281 nodes;
- Kiwipete perft depth 3: 97,862 nodes;
- castling, en passant, all four promotions, checkmate and stalemate;
- atomic rejection of malformed FEN and invalid/overflowing move applications.

## Build and test

From the repository root:

```sh
make -C programs chess-build
make -C programs test
make -C programs size
```

The shared size script emits the selected compact executable to `programs/build/size/chess-linux-x86_64` and records its exact byte count and SHA-256. The Chess-specific workflow additionally measures four compiler configurations and uploads the executable candidates.

## Scope limits

The engine does not implement repetition history, threefold/fivefold repetition, 50-move claims, 75-move automatic draws, or insufficient-material adjudication. It is not a complete FIDE tournament arbiter. The 3,904-byte figure is a reproducible engineering candidate, not an official record.
