# Othello / Reversi

Status: readable reference engine plus independently tested minimum-size candidates. The original Linux text-protocol selector measured 1,000 bytes. The current smallest measured candidates are 520 bytes (Linux x86-64 ELF) and 115 bytes (8086 DOS COM, normalized one-move profile). Neither is a complete interactive game or a Guinness-recognized record.

## Minimum-size candidates

| Candidate | Bytes | Interface and execution contract | SHA-256 |
|---|---:|---|---|
| Linux x86-64 compact binary selector | **520** | Static ELF; Linux syscalls only; 16-byte two-bitboard input and one-byte move/PASS/END output; section-header table removed | `3d96cb43a62cf5dc5b5ec7bc4871c92d00b4417976ee4c1040c6f21a15f72927` |
| 8086 DOS COM RAM-input selector v2 | **115** | Flat COM; caller supplies a sentinel-bordered 10×10 mailbox; one-byte move/PASS/END output in RAM | `ba39e2d4e18273f5c1636c7cd041c31c187652371fcb255972bf6891d9188af7` |
| 8086 DOS COM RAM-input selector v1 | 124 | Original normalized-input profile; same one-byte move/PASS/END interface | `569c275d0984f65dd4a43859bac8efcc016de808ef10b207c5790f734135a737` |
| Original Linux text protocol | 1,000 | Static x86-64 ELF; 64 ASCII cells plus side to move; coordinate/PASS/END output | `a7dba9c91aad64357550a2bbab638dea5cdab81d41bec8e5c0559b737cd3f6ba` |

The 520-byte ELF and 115-byte COM counts use different executable formats, CPU architectures, input representations, and caller contracts. Their byte counts must not be interpreted as a like-for-like ranking. The 115-byte COM is the most compact currently verified DOS candidate by raw file size; it relies on a preformatted caller-supplied RAM board.

## Behavior

The readable reference implementation uses two 64-bit bitboards, checks all eight directions, applies every bracketed flip, handles forced passes and terminal positions, and exposes a deterministic first-legal-move policy.

The compact Linux binary profile accepts exactly 16 bytes: two little-endian 64-bit bitboards (side to move first, opponent second). It returns one byte: 0–63 for the lowest-index legal square, 64 for PASS, or 65 for END. It uses Linux x86-64 syscalls and no C library or dynamic loader. The final candidate has no ELF section-header table; the ELF header and program header remain so the Linux kernel can load it.

The DOS COM profile uses an 8×8 board inside a 10×10 sentinel-bordered mailbox. Empty, own, opponent, and border cells are 0, 1, 2, and 0x0F. The caller normalizes the side to move as code 1. The program returns the lowest row-major legal index, PASS, or END in caller RAM. It does not apply flips or manage an entire match.

## Verification

- Linux binary selector: independent Python oracle passed 737 positions in GitHub Actions.
- DOS COM: NASM 3.01 output passed 737 random-game positions and 19 explicit directional-ray tests in a 16-bit x86 emulator. For the v2 profile, NASM's `-Ox` build produced the same 115-byte file and hash (v1 remains 124 bytes).
- The complete DOS COM byte count includes all executable code and embedded data. The Python harness and emulator are test dependencies only.
- The Shogi 145-byte COM is a pseudo-legal move generator over a mailbox board and emits move pairs. The Othello v2 115-byte COM is a one-byte legal-move selector over a padded Othello board. These contracts differ; raw byte counts alone do not establish that one is a smaller implementation of the same task.

See [the binary protocol](SPEC-BINARY.md), [the DOS COM contract](dos8086/README.md), and the [chronological optimization log](DEVELOPMENT-LOG.md). This repository does not claim an official Guinness record.
