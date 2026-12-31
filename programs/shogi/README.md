# Shogi — MINI-PROGRAMS

**Maintainer: YH192-Studio**  
**Final objective: propose a Guinness World Records title for this project and seek official recognition.**

This is the continuation of the original MINI-SHOGI project. The C11 reference engine, tests, size experiments, DOS COM assembly, measurement scripts, research, and chronological development log now live together under this directory.

## Project status

The readable C11 reference implements standard Shogi movement, captures, promotion, drops, king safety, nifu, dead-rank restrictions, uchifuzume, checkmate, the documented USI subset, and repetition/perpetual-check detection. Entering-king and 500-move impasse checks are partial; full tournament adjudication and complete USI compatibility are not claimed. The engine uses deterministic first-legal-action selection, not strategic search.

### Verified size profiles

| Profile | Size | Scope |
|---|---:|---|
| Linux x86-64 freestanding standard-start USI profile | **5,264 B** | Legal move generation/replay from the standard initial position; no libc, SFEN loader, repetition history, or move counter |
| Linux x86-64 freestanding text-only human game | **4,144 B** | Human vs computer, ASCII board/hands, USI move input; shared legal-action search and trusted generated-move path; GCC 15.2.0 one-load trimmed ELF |
| DOS COM standard-start move generator | **209 B** | NASM 3.01; initializes start position and emits 30 pseudo-legal board-move pairs |
| DOS COM first-move selector component | **91 B** | Verified caller-board, Black-side one-step pseudo-legal selector; not a playable game |
| DOS COM RAM-input move generator | **145 B** | NASM 3.01; caller-supplied mailbox board; pseudo-legal board moves |
| Z80 integrated mailbox selector v10 | **55 B** | Raw Z80 image; shared-page forward scan; 130-byte mailbox; eight unpromoted Black piece kinds; one-step candidates |
| Z80 integrated mailbox selector v9 | **57 B** | Raw Z80 image; bit-encoded mailbox scan; eight unpromoted Black piece kinds; one-step pseudo-legal candidates |
| Z80 integrated mailbox selector v7 | **58 B** | Raw Z80 image; inlined reverse 130-byte mailbox scan; eight unpromoted Black piece kinds; one-step pseudo-legal candidates |
| Z80 shared-page layout experiment v8 | 59 B | Raw Z80 image; board at 8001h–8082h, code starts at 8083h; 72 oracle cases; larger than v7 |
| Z80 integrated mailbox selector v6 | **63 B** | Raw Z80 image; reverse 130-byte mailbox scan; eight unpromoted Black piece kinds; one-step pseudo-legal candidates |
| Z80 integrated mailbox selector v4 | **68 B** | Raw Z80 image; board scan; eight unpromoted Black piece kinds; one-step pseudo-legal candidates |
| DOS COM minimum interaction prototype | **288 B** | NASM 3.01; reduced-rule human input/computer reply; not standard Shogi |
| DOS COM input-checked prototype | **289 B** | v8; rejects empty source squares; reduced rules |
| DOS COM side-checked prototype | **299 B** | v11; rejects empty sources and human attempts to move opponent-side pieces; reduced rules |
| DOS COM multi-check prototype | **307 B** | v13; also rejects friendly-occupied destinations; reduced rules |

The freestanding 5,264 B Linux ELF is a separate playable-engine profile. It uses direct Linux x86-64 syscalls and has no libc or dynamic-loader dependency. It accepts the standard-start USI workflow and filters legal moves; it does not load arbitrary SFEN positions, maintain in-process repetition history, or track move numbers. Its 5,264-byte size is therefore not the same contract as a general-purpose full-SFEN USI engine. The 5,264 B candidate, SHA-256 `b76f0132746714904fd0315b06fccc57cb32df258a0d54c2a4fba2010990f548`, passed the freestanding protocol tests in [GitHub Actions run #51913014049](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51913014049). It is 8 bytes smaller than the prior 5,272 B candidate.

The 145 B and 209 B DOS COM files are pseudo-legal board-move generators; the 91 B 8086 COM file and 55 B Z80 image are first-one-step selector components. None is a complete playable Shogi program. The 55 B Z80 selector has a different board encoding and caller memory contract from the DOS COM programs; all selector comparisons are limited to the explicitly tested one-step candidate-selection task. The 288 B v4 DOS COM file is the smallest interaction prototype, but it is also reduced-rule: captures are discarded and movement geometry, promotion, drops, hands, sliding-piece range, king safety, checkmate, and repetition are omitted. The 289 B v8 adds empty-source rejection, the 299 B v11 also rejects human attempts to move opponent-side pieces, and the 307 B v13 additionally rejects friendly-occupied destinations. All passed their recorded interaction tests in [DOS CI run 52043824001](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52043824001). Do not compare these components with the 4,144 B human-playable terminal engine as equivalent functionality. Details, hashes and per-version contracts are in [the DOS COM experiment notes](dos8086/README.md).

An earlier build of the unchanged RAM-input source measured 152 B with a different NASM toolchain. The current CI pins NASM 3.01 and reproduces 145 B. The 152-byte result remains in the chronological log as a historical measurement, not the current best. Its SHA-256 is `31b9f209f283902b1a9597abb49308ad6d9f20c1d6bf4b76a902587c85461fc8`. The standard-start 209 B image hash is `441da293fb498345ef9f8c63eebc36c2dd240b965a30e9582f63fe66ea9796c5`.

The smallest verified caller-assisted Z80 selector component is 20 bytes (71 independent one-step oracle cases; SHA-256 `431cf0beb2cd1c4630c557e8d67fa4b30461df7028da9b09e676a7c23c65d999`; [CI run 52911161352](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52911161352)). The smallest integrated Z80 mailbox selector is now **55 bytes**: code, descriptors and direction data occupy page 80h at 8000h–8036h, while the 130-byte mailbox occupies 807Eh–80FFh with a leading sentinel guard at 807Dh. This lets the move selector use `LD D,H` and lets the forward scan terminate on the `FFh`→`00h` wrap (72 oracle cases; SHA-256 `f5062d4f58805454745240e30fbb8aad9a1133bdf141bdf8f4febf83a5dc2c09`; [CI run 52924434680](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52924434680)). The 57-byte v9, 58-byte v7, 59-byte shared-page v8, 63-byte v6, 66-byte v5, 68-byte v4, 71-byte v3, 75-byte v2, and 77-byte v1 versions remain available. The 55-byte image is 36 bytes (39.6%) smaller than the 91-byte 8086 board-scanning selector under a narrowly similar one-step contract; board encodings and output ABIs differ, so this is an engineering comparison rather than a claim of perfectly identical binaries. These are selector components, not complete Shogi games: they omit promoted pieces, sliding-ray traversal, drops, king safety and text interaction. The older 28-byte MOS 6502 result is retained as historical evidence, but its source and test files are absent from the current main-branch tree and it is not reproducible from this checkout. The smallest complete human-playable standard-start terminal game remains the separate 4,144-byte Linux ELF. See [the cross-architecture microcomponent matrix](docs/microcomponent-size-matrix.md) for exact contracts and measurements.

The pinned MDL 2.6.3 optimization experiment is also recorded: pattern optimization and code reorganization saved 0 bytes, and search-based optimization applied 0 transformations. Its data optimizer reported an 8-byte containment hint, but no safe binary rewrite was produced; both optimized outputs remained 55 bytes with the same SHA-256 and passed the independent 72-case oracle. See [the prior-art and optimizer experiment notes](docs/prior-art-and-techniques.md).

### Text-only human game

A separate freestanding Linux x86-64 executable is available for direct human play. It uses only an ASCII board, ASCII hand display, and typed USI moves; there is no GUI or terminal UI dependency. The human plays Black and the program plays White using a deterministic first-legal-move policy. The verified one-load ELF candidate is 4,144 bytes after stripping and removing non-loadable section metadata (SHA-256 `da2815fc5e773e73e975e2c729fb4182437d3db30a903f5095e263ddce0efad2`), using the GCC 15.2.0 `gcc-shared-search-proven-capacity` matrix profile. It passed the extended human-interaction test and size matrix in [terminal CI run 52066917778](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52066917778). This unifies the terminal's human-side legal-action-existence check and CPU first-legal-action search. The earlier 4,176-byte default-GCC shared-search build, 4,208-byte shared-search build, 4,496-byte trusted-generated build, 4,656-byte compact-UI build and 4,816-byte original release remain verified historical baselines. The terminal-only capacity flag is safe under the documented 523-slot upper bound; reference builds retain defensive count checks. The selected build removes both prior experimental GCC flags, which made the linked output 32 bytes larger. See [terminal implementation and instructions](terminal/README.md) and the [terminal development log](terminal/DEVELOPMENT-LOG.md).

## Build and verify

From the repository root:

```sh
make shogi
make shogi-test
make shogi-size
make shogi-terminal
make shogi-terminal-test
make shogi-terminal-size
make shogi-terminal-matrix
```

Or enter this directory:

```sh
make
make test
make size
make terminal-build
make terminal-test
make terminal-size
make terminal-size-matrix
```

The normal C build needs a C11 compiler. The DOS COM experiment additionally uses NASM. Independent DOS execution tests use Python and Unicorn; those are verification dependencies, not runtime dependencies of the COM binary.

## Layout

- `src/` — C11 reference and freestanding runtime profiles
- `tests/` — rule, protocol, and independent verification
- `dos8086/` — flat-binary x86 assembly candidates, with explicit per-candidate rule scope
- `z80/` — raw Z80 selector candidates and their independent emulator tests
- `bench/` — reproducible executable-size experiments
- `docs/` — Shogi rules, protocol, record definition, and development history
- `terminal/` — minimal human game and executable-size experiments

All Shogi implementation files are inside `programs/shogi/`. The project-wide website and shared Guinness strategy remain at repository level.

## Guinness objective

This is one independent record project in MINI-PROGRAMS. Its record title, supported rules, executable format, target platform, byte-counting method, and evidence requirements must be proposed and accepted by Guinness before an official attempt is described as approved. No official Shogi record is claimed.

See [the record definition](docs/record-definition.md), [the historical 100-byte DOS COM experiment](docs/100-byte-target.md), [the historical 300-byte target](docs/300-byte-target.md), [the historical 100-byte platform decision](docs/100-byte-target.md), [the chronological development log](docs/development-log.md), and the [preserved experiment-branch index](docs/experiment-branches.md).
