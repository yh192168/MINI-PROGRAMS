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
| Linux x86-64 freestanding text-only human game | **4,816 B** | Human vs computer, ASCII board/hands, USI move input; GCC 15.2.0 one-load trimmed ELF |
| DOS COM standard-start move generator | **209 B** | NASM 3.01; initializes start position and emits 30 pseudo-legal board-move pairs |
| DOS COM RAM-input move generator | **145 B** | NASM 3.01; caller-supplied mailbox board; pseudo-legal board moves |
| DOS COM text interaction prototype | **288 B** | NASM 3.01; human input and deterministic one-step reply; reduced rules only, not standard Shogi |

The freestanding 5,264 B Linux ELF is a separate playable-engine profile. It uses direct Linux x86-64 syscalls and has no libc or dynamic-loader dependency. It accepts the standard-start USI workflow and filters legal moves; it does not load arbitrary SFEN positions, maintain in-process repetition history, or track move numbers. Its 5,264-byte size is therefore not the same contract as a general-purpose full-SFEN USI engine. The 5,264 B candidate, SHA-256 `b76f0132746714904fd0315b06fccc57cb32df258a0d54c2a4fba2010990f548`, passed the freestanding protocol tests in [GitHub Actions run #51913014049](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51913014049). It is 8 bytes smaller than the prior 5,272 B candidate.

The 145 B and 209 B files are narrow assembly experiments, **not playable Shogi programs**. The 288 B DOS COM file (`shogi_tiny_game_v4.asm`, SHA-256 `5ccba47c3d01b914533ef136409b58f06868fbda7f9183882ac7e586ef24fd73`) has a human-input/computer-response loop and passed an internal-board test, but it is also **not standard Shogi**: human input is trusted, captures are discarded, and promotion, drops, hands, sliding-piece range, king safety, checkmate, and repetition are omitted. Do not compare any of these byte counts with the 4,816 B human-playable terminal engine as equivalent functionality. Details and the exact binary hash are in [the DOS COM experiment notes](dos8086/README.md).

An earlier build of the unchanged RAM-input source measured 152 B with a different NASM toolchain. The current CI pins NASM 3.01 and reproduces 145 B. The 152-byte result remains in the chronological log as a historical measurement, not the current best. Its SHA-256 is `31b9f209f283902b1a9597abb49308ad6d9f20c1d6bf4b76a902587c85461fc8`. The standard-start 209 B image hash is `441da293fb498345ef9f8c63eebc36c2dd240b965a30e9582f63fe66ea9796c5`.

**The active target remains 300 bytes for a standard-Shogi executable. It has not been achieved.** The 288-byte DOS COM prototype meets the size threshold only by omitting standard rules; a 292-byte v5 variant additionally rejects empty source squares, but still does not validate legal Shogi moves; the smallest verified human-playable standard-rule-oriented executable remains the 4,816-byte Linux terminal game. The 100-byte component experiment is historical; its 145-byte result is only a pseudo-legal move generator. See `docs/300-byte-target.md`, `docs/100-byte-target.md`, and `docs/size-measurement.md` for the separate contracts and measurements.

### Text-only human game

A separate freestanding Linux x86-64 executable is available for direct human play. It uses only an ASCII board, ASCII hand display, and typed USI moves; there is no GUI or terminal UI dependency. The human plays Black and the program plays White using a deterministic first-legal-move policy. The verified one-load ELF candidate is 4,816 bytes after stripping and removing non-loadable section metadata (SHA-256 `50ed9081649462f86b6a535d92e53fb320ef52c70d1f8c5f4110c50fa5bfed4f`), using GCC `-fno-tree-dominator-opts`. It passed the human-interaction test in [size-matrix CI run 52040374277](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52040374277). See [terminal implementation and instructions](terminal/README.md) and the [terminal development log](terminal/DEVELOPMENT-LOG.md).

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
- `bench/` — reproducible executable-size experiments
- `docs/` — Shogi rules, protocol, record definition, and development history
- `terminal/` — minimal human game and executable-size experiments

All Shogi implementation files are inside `programs/shogi/`. The project-wide website and shared Guinness strategy remain at repository level.

## Guinness objective

This is one independent record project in MINI-PROGRAMS. Its record title, supported rules, executable format, target platform, byte-counting method, and evidence requirements must be proposed and accepted by Guinness before an official attempt is described as approved. No official Shogi record is claimed.

See [the record definition](docs/record-definition.md), [the active 300-byte target](docs/300-byte-target.md), [the historical 100-byte platform decision](docs/100-byte-target.md), [the chronological development log](docs/development-log.md), and the [preserved experiment-branch index](docs/experiment-branches.md).
