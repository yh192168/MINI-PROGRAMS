# Chess

Status: readable 0x88 reference engine plus a verified **3,536-byte freestanding Linux x86-64 executable candidate**.

**Stretch target: a playable chess computer program in 100 bytes or fewer.** The current FEN-to-UCI ELF is retained as a rules/reference baseline. See [the 100-byte target and platform research](100-byte-target.md).

The reference engine implements orthodox movement, captures, check detection, legal-move filtering, castling, en passant, all four promotion choices, checkmate, stalemate, FEN input, and UCI coordinate output. The opponent selects the first legal move in deterministic generation order. Repetition and complete draw adjudication remain out of scope.

## Current minimum candidate

| Candidate | Complete ELF bytes | Compiler flags | SHA-256 |
|---|---:|---|---|
| **Freestanding FEN → UCI, stripped ELF** | **3,536** | GCC 15.2.0, `-Oz -flto -fno-ipa-cp`, `CHESS_TINY_PROFILE` | `b1a87bbf33280fe47460f03a42aca4f5d8ad915349a68647da3f016524da291c` |
| `-Oz -flto -fno-inline-small-functions` | 3,776 | GCC 15.2.0 | `28a36c35c6ffca2d50c5a786097e8a6eea9dc9659a7e7c43e045910ba3e34aaa` |
| `-Oz -flto` | 3,792 | GCC 15.2.0 | `63c9d742c0ed3d267ab82a967c5cb976348d80ac35c062b0d067be6d534a1660` |
| `-Os -flto` | 3,872 | GCC 15.2.0 | `2f21d98c40c765413db28e06e7b321b27655e6aa8ef9f076237e1ceba6f87f54` |
| `-Oz -flto -fno-tree-switch-conversion` | 3,808 | GCC 15.2.0 | `875a1f94bae6ac4be9aa31aada66405240900f78f179d80305647d2e857c293c` |
| `-Oz -flto -fno-ipa-cp` is smallest across the 18 tested compiler variants. | | | |

All values count the **complete loadable ELF image**, including its ELF header and program header. The post-link minimizer removes the unused ELF section-header table while retaining the single `PT_LOAD` segment required by the Linux loader. It does not remove program code or data.

The selected 3,536-byte image is 176 bytes (4.66%) smaller than the previous 3,776-byte candidate, and 520 bytes (12.62%) smaller than the earlier 4,120-byte `-Oz` ELF before section-header removal.

## Small interactive comparison baseline

A reproducible external reduced-rules program is retained under [experiments/atto](experiments/atto/README.md): **AttoChess, 272-byte Intel 80186 DOS COM**. Its source and complete inherited MIT notice are preserved. GitHub Actions run [#52048266143](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52048266143) successfully rebuilt the exact 272-byte image and matched its published source and binary SHA-256 fingerprints. A separate Unicorn 2.1.4 runtime-regression step is now being added; until that updated run passes, only the build/fingerprint result is confirmed.

AttoChess is an external comparison baseline, not the current MINI-PROGRAMS engine. It self-initializes, prints a board, reads coordinates, and searches four plies, but deliberately omits castling, en passant, promotion, complete check/checkmate adjudication, and full move validation. The Z80 66–84-byte experiments are smaller board editors only; they are not playable chess engines.

## Runtime and implementation

The executable uses only Linux x86-64 `read`, `write`, and `exit` syscalls. It is statically linked with no C library, dynamic loader, or undefined external symbols. Its input FEN is read into a bounded 256-byte buffer and parsed in place by the compact CLI profile. The readable reference API keeps the const-input, atomic-parse behavior and its external-argument guards; the tiny profile omits checks that are unreachable through its fixed CLI call path.

The optimized build is not a separate chess implementation: it shares the reference move-generation code. The deterministic opponent returns the first legal UCI move. It does not search for a strategically strong move.

## Verification

GitHub Actions run [#51913886395](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51913886395) passed the reference engine tests and all 22 size variants, including four combined IPA/tree-optimization profiles. The tiny executable was compared with the reference over **8 valid FEN positions**, including en passant, and both programs rejected **7 invalid FEN inputs**. Each compact variant passed the protocol comparison and had no undefined external symbols.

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

The shared size script emits the selected compact executable to `programs/build/size/chess-linux-x86_64` and records its exact byte count and SHA-256. The Chess-specific workflow measures multiple compiler configurations and uploads the executable candidates. The shared size benchmark now uses the 3,536-byte `-fno-ipa-cp` configuration.

## Scope limits

The engine does not implement repetition history, threefold/fivefold repetition, 50-move claims, 75-move automatic draws, or insufficient-material adjudication. It is not a complete FIDE tournament arbiter. The 3,536-byte figure is a reproducible engineering candidate, not an official record.
