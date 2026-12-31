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
| Linux i386 freestanding text-only human game | **3,904 B** | Current smallest playable profile; ELF32 ET_EXEC, one PT_LOAD, 80386 code, `-Oz -flto -fjump-tables`; no libc or multilib runtime |
| Linux x86-64 freestanding text-only human game | **4,144 B** | Native 64-bit alternative; same ASCII/USI behavior, shared legal-action search and trusted generated-move path |
| DOS COM standard-start move generator | **209 B** | NASM 3.01; initializes start position and emits 30 pseudo-legal board-move pairs |
| DOS COM first-move selector, self-initializing entry profile | **75 B** | Compact Pawn/Lance class ABI; component only, not a playable game |
| Z80 raw-binary single-source selector, zero-empty ABI | **18 B** | 10 B code + 8 B direction data; Knight reuses shared vectors through a -10 source bias; not a game |
| MOS 6502 raw-binary single-source selector | **23 B** | 15 B code + 8 B direction data; N flag reports exhaustion; not a game |
| SM83/Game Boy raw-binary single-source selector | **19 B** | 11 B code + 8 B direction data; helper only, not full ROM |
| Z80 raw-binary single-source selector | **21 B** | 11 B code + 10 B direction data; caller selects source/list; not a game |
| Intel 8080 raw-binary single-source selector | **20 B** | 12 B code + 8 B direction data; caller selects source/list; not a game |
| DOS COM generic direction-mask selector | **25 B** | 17 B code + 8 B direction data; Knight reuses -11/-9 with caller DI bias -10; 89 oracle cases; not a game |
| DOS COM piece-aware single-source selector | **45 B** | Caller supplies source and piece class; mask/vector tables included; not a game |
| DOS COM first-move selector, full-board occupancy-only preloaded payload | **61 B** | Scans compact 10×13 board; preloaded ABI; not standalone |
| DOS COM first-move selector, preloaded payload (historical) | **63 B** | BX/BP/DI/CX/DF preloaded ABI; not standalone and not a game |
| DOS COM RAM-input move generator | **145 B** | NASM 3.01; caller-supplied mailbox board; pseudo-legal board moves |
| DOS COM minimum interaction prototype | **288 B** | NASM 3.01; reduced-rule human input/computer reply; not standard Shogi |
| DOS COM input-checked prototype | **289 B** | v8; rejects empty source squares; reduced rules |
| DOS COM side-checked prototype | **299 B** | v11; rejects empty sources and human attempts to move opponent-side pieces; reduced rules |
| DOS COM multi-check prototype | **307 B** | v13; also rejects friendly-occupied destinations; reduced rules |

The freestanding 5,264 B Linux ELF is a separate playable-engine profile. It uses direct Linux x86-64 syscalls and has no libc or dynamic-loader dependency. It accepts the standard-start USI workflow and filters legal moves; it does not load arbitrary SFEN positions, maintain in-process repetition history, or track move numbers. Its 5,264-byte size is therefore not the same contract as a general-purpose full-SFEN USI engine. The 5,264 B candidate, SHA-256 `b76f0132746714904fd0315b06fccc57cb32df258a0d54c2a4fba2010990f548`, passed the freestanding protocol tests in [GitHub Actions run #51913014049](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51913014049). It is 8 bytes smaller than the prior 5,272 B candidate.

The 145 B and 209 B files are narrow assembly experiments, **not playable Shogi programs**. The 288 B v4 file is the smallest interaction prototype. The 289 B v8 adds empty-source rejection, the 299 B v11 also rejects human attempts to move opponent-side pieces, and the 307 B v13 additionally rejects friendly-occupied destinations. All passed their recorded interaction tests in [DOS CI run 52043824001](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52043824001). None is **standard Shogi**: captures are discarded and movement geometry, promotion, drops, hands, sliding-piece range, king safety, checkmate, and repetition are omitted. Do not compare these byte counts with the 4,656 B human-playable terminal engine as equivalent functionality. Details, hashes and per-version contracts are in [the DOS COM experiment notes](dos8086/README.md).

An earlier build of the unchanged RAM-input source measured 152 B with a different NASM toolchain. The current CI pins NASM 3.01 and reproduces 145 B. The 152-byte result remains in the chronological log as a historical measurement, not the current best. Its SHA-256 is `31b9f209f283902b1a9597abb49308ad6d9f20c1d6bf4b76a902587c85461fc8`. The standard-start 209 B image hash is `441da293fb498345ef9f8c63eebc36c2dd240b965a30e9582f63fe66ea9796c5`.

**The original 100-byte DOS COM entry-point milestone has been achieved by the 75-byte profile. The 61-byte full-board COM payload is a separate register-preloaded entry ABI. The 18-byte zero-empty Z80, 19-byte SM83, 20-byte Intel 8080 and 23-byte MOS 6502 images are subroutines whose caller supplies a selected source and vector list; the 25/45-byte 8086 images are register-preloaded COM payloads whose caller-side source selection or mask preparation is excluded. The active targets of 74 bytes (entry profile) and 60 bytes (full-board callable) apply only to the 8086 full-board track.** This is a component target, not a complete playable Shogi game. The smallest artifact is 288 B but has no move-input validation. The smallest with empty-source rejection is 289 B; the smallest with both empty-source and opponent-side-source rejection is 299 B. The broadest tested input-sanity checks are in v13 at 307 B. None validates standard movement geometry or implements the remaining standard rules. The smallest verified human-playable standard-start terminal game is now the 3,904-byte Linux i386 terminal build; the earlier 4,144-byte x86-64 build remains a native 64-bit alternative. The 100-byte milestone has been reached by a separate narrow selector component; its 145-byte result is a general pseudo-legal move generator. See [the cross-architecture microcomponent matrix](docs/microcomponent-size-matrix.md) for exact helper ABIs, and [the Intel 8080 helper notes](i8080/README.md) for the 20-byte 8080 port, [the 8086 100-byte track](docs/100-byte-target.md) for the separate 75-byte entry and 61-byte full-board profiles, and [the historical 300-byte target](docs/300-byte-target.md) for the reduced-rule interaction experiments.

### Cross-architecture microcomponents

The smallest verified selected-source helper is the 18-byte zero-empty Z80 profile. Its 21-byte predecessor uses the earlier 80h-empty encoding. The same two-byte Knight-table removal yields 19 bytes on SM83 and 20 bytes on Intel 8080; the MOS 6502 translation measures 23 bytes with a different flag-return ABI. All four active helpers now use only eight shared direction bytes; the Knight reuses the common -11/-9 pair by biasing the caller's source offset by -10. Their latest tests use 89 independent oracle cases, including file-edge and top-corner Knight cases. All four active helpers now share an eight-byte direction table. Knight selection reuses the common -11/-9 pair by biasing the source offset by -10. Their latest tests use 89 independent oracle cases, including file-edge and top-corner Knight positions. These helpers do not reduce the 61-byte/75-byte 8086 full-board profiles, whose contracts include scanning the mailbox for a source piece.

### Text-only human game

A separate freestanding Linux executable is available for direct human play. It uses an ASCII board, ASCII hand display and typed USI moves; there is no GUI or terminal UI dependency. The human plays Black and the program plays White using a deterministic first-legal-action policy.

The current smallest verified playable profile is **3,904 bytes**, Linux i386 ELF32 ET_EXEC (SHA-256 `853566c79b4a92f72d6fb534243437245c4c8e0ecd99ff7ccdd5bb9a8e98387f`). It was built with GCC 15.2.0, `-m32 -march=i386 -Oz -flto -fjump-tables`, direct Linux `int 0x80` calls, one PT_LOAD, no libc, no dynamic loader and no undefined symbols. The exact minimized binary passed the terminal interaction tests and ELF32 structural checks in [terminal CI run 52892557881](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52892557881). Its source build uses `-nostdinc` with minimal GCC-intrinsic `stddef.h` / `stdint.h` definitions; no 32-bit libc development package is required. The prior `-fno-jump-tables` i386 candidate measured 3,944 bytes.

The previous **4,144-byte Linux x86-64** profile remains available as a native 64-bit alternative (SHA-256 `da2815fc5e773e73e975e2c729fb4182437d3db30a903f5095e263ddce0efad2`; [terminal CI run 52066917778](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52066917778)). The new i386 candidate is 240 bytes smaller. Both share the same Shogi logic and declared limitations. The game starts from the standard position, omits arbitrary SFEN loading and repetition history, and does not adjudicate every tournament ending. See [terminal implementation and instructions](terminal/README.md) and the [terminal development log](terminal/DEVELOPMENT-LOG.md).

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
make -C programs/shogi terminal-i386-build terminal-i386-test terminal-i386-size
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
make terminal-i386-build
make terminal-i386-test
make terminal-i386-size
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

See [the record definition](docs/record-definition.md), [the active 60-byte preloaded-payload target](docs/100-byte-target.md), [the historical 300-byte target](docs/300-byte-target.md), [the historical 100-byte platform decision](docs/100-byte-target.md), [the chronological development log](docs/development-log.md), and the [preserved experiment-branch index](docs/experiment-branches.md).
