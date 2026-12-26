# Chess

Status: readable 0x88 reference engine plus a verified **3,776-byte freestanding Linux x86-64 executable candidate**.

The reference engine implements orthodox movement, captures, check detection, legal-move filtering, castling, en passant, all four promotion choices, checkmate, stalemate, FEN input, and UCI coordinate output. The opponent selects the first legal move in deterministic generation order. Repetition and complete draw adjudication remain out of scope.

## Current minimum candidate

| Candidate | Complete ELF bytes | Compiler flags | SHA-256 |
|---|---:|---|---|
| **Freestanding FEN → UCI, stripped ELF** | **3,776** | GCC 15.2.0, `-Oz -flto -fno-inline-small-functions`, `CHESS_TINY_PROFILE` | `e7a4d70d0c7efa467127cb6c3c688d83b198c14ec5902ebb71180a65110d752b` |
| `-Oz -flto`, stripped ELF | 3,792 | GCC 15.2.0 | `0429d8c6c973ef6591d84c4c45cdcea60b5a1723bd2b46085c163f10b09b1b9f` |
| `-Os -flto`, stripped ELF | 3,872 | GCC 15.2.0 | `6537493d920b84095ed9467527cb2971fd8d99a4e765e51e54515652b3c82d31` |
| `-Oz -flto -fno-tree-switch-conversion`, stripped ELF | 3,808 | GCC 15.2.0 | `bb57c8549bdf4468f2f3bdb760e7c1b09ed7fa444f7d53536047f32ec4840a25` |

All values count the **complete loadable ELF image**, including its ELF header and program header. The post-link minimizer removes the unused ELF section-header table while retaining the single `PT_LOAD` segment required by the Linux loader. It does not remove program code or data.

The selected 3,776-byte image is 128 bytes (3.28%) smaller than the previous 3,904-byte candidate, and 344 bytes (8.34%) smaller than the earlier 4,120-byte `-Oz` ELF before section-header removal.

## Runtime and implementation

The executable uses only Linux x86-64 `read`, `write`, and `exit` syscalls. It is statically linked with no C library, dynamic loader, or undefined external symbols. Its input FEN is read into a bounded 256-byte buffer and parsed in place by the compact CLI profile. The readable reference API keeps the const-input, atomic-parse behavior and its external-argument guards; the tiny profile omits checks that are unreachable through its fixed CLI call path.

The optimized build is not a separate chess implementation: it shares the reference move-generation code. The deterministic opponent returns the first legal UCI move. It does not search for a strategically strong move.

## Verification

GitHub Actions run [#51911805521](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51911805521) passed the reference engine tests and all nine size variants. The tiny executable was compared with the reference over **8 valid FEN positions**, including en passant, and both programs rejected **7 invalid FEN inputs**. Each compact variant passed the protocol comparison and had no undefined external symbols.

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

The shared size script emits the selected compact executable to `programs/build/size/chess-linux-x86_64` and records its exact byte count and SHA-256. The Chess-specific workflow measures multiple compiler configurations and uploads the executable candidates. The shared size benchmark now uses the 3,776-byte `-fno-inline-small-functions` configuration.

## Scope limits

The engine does not implement repetition history, threefold/fivefold repetition, 50-move claims, 75-move automatic draws, or insufficient-material adjudication. It is not a complete FIDE tournament arbiter. The 3,776-byte figure is a reproducible engineering candidate, not an official record.
