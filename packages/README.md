# MINI-PROGRAMS — verified smallest-candidate packages

This directory records the historical v1.0.0 package set: six independently rebuildable project packages and one combined bundle. It predates Tetris and later size reductions.

## Current package index

| Project | Packaged executable | Platform / format | Scope |
|---|---:|---|---|
| Shogi | **145 B** | Intel 8086 DOS COM | Caller-supplied mailbox, pseudo-legal board-move generator |
| Calculator | **880 B** | Linux x86-64 static ELF | One bounded integer expression; +, -, *, / |
| Othello | **57 B** | Intel 8086 DOS COM | Caller-supplied mailbox, first legal move selector |
| Chess | **4,248 B** | Linux x86-64 static ELF | FEN input to one legal UCI move |
| Pong | **1,728 B** | Linux x86-64 static ELF | Complete interactive terminal game versus CPU |
| Standalone executable | **512 B** | PC-compatible BIOS boot sector | Boot and write one character to VGA text output |

Othello also includes its independently verified 520-byte Linux binary-protocol profile. The standalone package includes two alternative 512-byte boot sectors: 14 bytes of direct-VGA instructions and 9 bytes using BIOS teletype service.

These sizes are not a ranking of equivalent functions. Some candidates are narrow position selectors or generators; others are complete applications. Their architecture, executable format, input/output contract, firmware or operating-system dependencies, and excluded features are recorded in each package's `PACKAGE.md` and `manifest.json`.

## Downloads

The v1.0.0 GitHub Release is the historical package snapshot:

[MINI-PROGRAMS — verified smallest candidates](https://github.com/yh192168/MINI-PROGRAMS/releases/tag/smallest-candidates-v1.0.0)

Current package CI uploads build outputs as workflow artifacts. It no longer overwrites the v1.0.0 release. A new version will be published only after its package manifests, build scripts, tests, and project set are updated together.

## Rebuild and test

Requirements: NASM 3.01, a GCC-compatible C compiler supporting the recorded flags, Python 3, the Python `unicorn` package for 16-bit tests, and `zip`.

From the repository root:

```sh
make packages
```

This builds the exact candidates, runs their independent test suites, checks the expected byte counts and SHA-256 hashes, and creates ZIP files under `dist/packages/`.

Each downloaded ZIP contains the executable, its source files, relevant tests, package notes, and a project-specific `build.sh`. The ZIP's `SHA256SUMS` covers every file in that package except the checksum file itself.

## Record status

These are reproducible engineering candidates, not Guinness-certified records. A package's measured byte count applies only to its stated platform, format, toolchain, and function contract. No unimplemented project is represented by an empty or placeholder executable.
