# Shogi experiment branch archive

Maintained by YH192-Studio in MINI-PROGRAMS.

This index records the experimental Git branches created during the original MINI-SHOGI development. Their source snapshots and branch commit histories remain available in this repository. Many are isolated experiments, failed optimizations, or alternate approaches, so they are preserved separately rather than merged into the current main implementation.

**Current mainline:** `programs/shogi/`  
**Current size objective:** 100 B (not yet achieved)  
**Current verified DOS COM candidate:** 145 B, NASM 3.01, RAM-input pseudo-legal board-move generator  
**Standard-start baseline:** 209 B, pseudo-legal board-move generator

## Preserved branches

At the migration audit, GitHub reported 142 preserved experiment, research, verification, and full-rules branches. The full live branch list is available on [GitHub → Branches](https://github.com/yh192168/MINI-PROGRAMS/branches/all).

The branch families include:

- `experiment/dos8086-*`: individual x86 instruction, register allocation, direction table, mailbox, sentinel, scanning, and output-layout optimizations.
- `experiment/dos-com-100-byte`: the 100-byte DOS COM objective and the Z80 challenger research.
- `experiment/z80-354-design`: Z80 architecture/design exploration.
- `experiment/platform-size-survey`, `experiment/elf-sectionless-minimal`, and `experiment/freestanding-size-alignment`: executable format and target-platform investigations.
- `research/*`: bit-piece maps, bitwise indexing, ELF header overlap, i386 size optimization, snapshot protocols, and strict-input fast paths.
- `verify/*`: independent size-matrix and binary-compression experiments.
- `full-rules-engine`: the separate rules-complete Shogi development line.

Each branch preserves a commit snapshot. Branches that did not become smaller are retained because their failed results and design changes are useful evidence.

## History policy

- The full chronological development log is `development-log.md`; this index does not replace or abbreviate it.
- Current code and tests live under `../src/`, `../tests/`, `../dos8086/`, and `../bench/`.
- Do not delete an experiment merely because it did not reduce size.
- When adopting an experiment, port the minimal change into main, rerun the shared tests, record the exact size delta, and link the original branch in the log.
- Git history, test logs, hashes, and independently reproducible builds form the eventual Guinness evidence trail.

Historical branches are engineering evidence, not proof of an official record attempt. Only a binary satisfying the title-specific Guinness guideline and passing its required verification can be submitted.
