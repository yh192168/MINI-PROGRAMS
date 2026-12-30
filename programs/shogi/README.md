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
| Linux x86-64 freestanding text-only human game | **4,048 B** | Human vs computer, ASCII board/hands, USI move input; shared legal-action search and trusted generated-move path; GCC 15.2.0 one-load trimmed ELF |
| DOS COM standard-start move generator | **209 B** | NASM 3.01; initializes start position and emits 30 pseudo-legal board-move pairs |
| DOS COM first-move selector component | **91 B** | Verified caller-board, Black-side one-step pseudo-legal selector; not a playable game |
| Z80 flat-binary selected-source selector | **20 B** | Caller-preloaded source and direction list; 77 oracle cases across all 14 piece kinds; not a playable game; same-page board contract |
| Z80 compact-metadata B-status selector | **47 B** | Reordered 10-byte vector table; B=0 no move; special final sentinel; 132 oracle cases; not a game |
| Z80 carry-propagating sign-packed selector | **48 B** | Caller-prepared 7Fh-padded page; carry status from final sentinel; 132 oracle cases; not a game |
| Z80 direct-RET sign-packed selector | **49 B** | Caller-prepared sign-bit metadata board; direct RET Z; 132 oracle cases; not a game |
| Z80 sign-packed full-board selector | **51 B** | Caller-prepared sign-bit metadata board; source low byte in C; 132 oracle cases; not a game |
| Z80 inline packed-board full-board selector | **53 B** | Caller-prepared metadata board; inlined scan/check loop; source low byte in C; 132 oracle cases; not a game |
| Z80 packed-board full-board selector | **60 B** | Caller-prepared 256-byte metadata board; scans for first one-step candidate; 132 oracle cases; not a game |
| Z80 compact-class full-board selector | **79 B** | Caller-prepared 256-byte compact-class board; scans for first one-step candidate; 132 oracle cases; not a game |
| DOS COM 8086 selected-source comparator | **26 B** | Same logical operation and 71-case oracle as the Z80 component; full 16-bit address addition; not a playable game |
| DOS COM RAM-input move generator | **145 B** | NASM 3.01; caller-supplied mailbox board; pseudo-legal board moves |
| DOS COM minimum interaction prototype | **288 B** | NASM 3.01; reduced-rule human input/computer reply; not standard Shogi |
| DOS COM input-checked prototype | **289 B** | v8; rejects empty source squares; reduced rules |
| DOS COM side-checked prototype | **299 B** | v11; rejects empty sources and human attempts to move opponent-side pieces; reduced rules |
| DOS COM multi-check prototype | **307 B** | v13; also rejects friendly-occupied destinations; reduced rules |

The freestanding 5,264 B Linux ELF is a separate playable-engine profile. It uses direct Linux x86-64 syscalls and has no libc or dynamic-loader dependency. It accepts the standard-start USI workflow and filters legal moves; it does not load arbitrary SFEN positions, maintain in-process repetition history, or track move numbers. Its 5,264-byte size is therefore not the same contract as a general-purpose full-SFEN USI engine. The 5,264 B candidate, SHA-256 `b76f0132746714904fd0315b06fccc57cb32df258a0d54c2a4fba2010990f548`, passed the freestanding protocol tests in [GitHub Actions run #51913014049](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51913014049). It is 8 bytes smaller than the prior 5,272 B candidate.

The 20 B Z80 selected-source helper, 47 B compact-metadata Z80 selector, 48 B carry-propagating Z80 selector, 49 B direct-RET Z80 selector, 51 B sign-packed Z80 selector, 53 B inline packed-board Z80 selector, 60 B packed-board Z80 selector, 79 B compact-class Z80 selector, 26 B 8086 selected-source comparator, 91 B 8086 board-scanning selector, 145 B and 209 B files are narrow assembly components, **not playable Shogi programs**. The 20 B Z80 selector and 26 B 8086 comparator accept a caller-selected source piece and direction list. The 47/48/49/51/53/60/79 B Z80 candidates scan a caller-prepared 256-byte board and return a one-step candidate. The 47/48/49/51/53 B variants return the source low byte in C; the 60/79 B variants return the full source address in DE. The 47 B version returns B=0/no candidate and requires a special 81h dummy marker at offset FFh; the 48 B carry version instead requires a 7Fh sentinel at offset FFh. The Z80 components' exact ABIs, hashes and oracle results are documented in [the Z80 experiment notes](z80/README.md). The 288 B v4 file is the smallest interaction prototype. The 289 B v8 adds empty-source rejection, the 299 B v11 also rejects human attempts to move opponent-side pieces, and the 307 B v13 additionally rejects friendly-occupied destinations. All passed their recorded interaction tests in [DOS CI run 52043824001](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52043824001). None is **standard Shogi**: captures are discarded and movement geometry, promotion, drops, hands, sliding-piece range, king safety, checkmate, and repetition are omitted. Do not compare these byte counts with the 4,656 B human-playable terminal engine as equivalent functionality. Details, hashes and per-version contracts are in [the DOS COM experiment notes](dos8086/README.md).

An earlier build of the unchanged RAM-input source measured 152 B with a different NASM toolchain. The current CI pins NASM 3.01 and reproduces 145 B. The 152-byte result remains in the chronological log as a historical measurement, not the current best. Its SHA-256 is `31b9f209f283902b1a9597abb49308ad6d9f20c1d6bf4b76a902587c85461fc8`. The standard-start 209 B image hash is `441da293fb498345ef9f8c63eebc36c2dd240b965a30e9582f63fe66ea9796c5`.

**The 100-byte component milestone has been reached:** the 8086 board-scanning selector is 91 B. The Z80 line now has a **47 B compact-metadata full-board selector** (132 oracle cases). Its reordered direction table uses offsets 0, 2, 5 and 6, so the metadata can store a 1..8 direction count directly in the low nibble and the table offset in the high bits; this removes the count increment and reduces the image from 48 B to 47 B. It returns status in B (B=0 means no move). The 48 B carry-return selector remains an alternative with a simpler final sentinel condition. The 47/48/49/51/53 B variants return the source low byte in C; the 60/79 B variants return the full source address in DE. A separate 20 B Z80 helper remains the smallest selected-source component. All are one-step pseudo-legal components, not complete Shogi programs. The next reduction target is to include more of the caller's board-preparation work in the measured image without weakening correctness. The 288 B DOS interaction prototype remains reduced-rule and is not standard Shogi. The smallest verified human-playable standard-start terminal game is now the 4,048-byte Linux terminal game. See [the Z80 experiment notes](z80/README.md), [the 100-byte component history](docs/100-byte-target.md), and [the historical 300-byte target](docs/300-byte-target.md).

### Text-only human game

A separate freestanding Linux x86-64 executable is available for direct human play. It uses only an ASCII board, ASCII hand display, and typed USI moves; there is no GUI or terminal UI dependency. The human plays Black and the program plays White using a deterministic first-legal-move policy. The verified one-load ELF candidate is **4,048 bytes** after stripping and removing non-loadable section metadata (SHA-256 `368fb14b20a8dbb19dd41b03ef57d3dd37d0962cb35c62c3d77e428df21bcc56`), using GCC 15.2.0 with the `gcc-shared-search-sparse-startpos` profile. It passed the terminal interaction test in [terminal CI run #1673](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52689266775) and the size matrix in [run #1668](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52688990573). The terminal-only `MINI_SHOGI_STARTPOS_SPARSE_BSS` branch relies on the file-scope static `game` object being zeroed in ELF BSS by the Linux loader: it leaves empty board squares and hand slots untouched, fills the two back ranks and pawn ranks in one loop, and sets the four Rook/Bishop placements directly. The general reference API does not define this macro and retains normal initialization. A complete 81-byte static board image was 4,064 B; using `memset` for the two pawn rows in the sparse branch was 4,080 B, so the smaller nine-byte back-rank table plus direct loop stores are selected. Earlier profiles were 4,080 B (symmetric back rank + BSS start), 4,096 B (BSS start without the symmetry shortcut), 4,128 B (mailbox memset), and 4,144 B (loop initialization). The earlier 4,176-byte default-GCC shared-search build, 4,208-byte shared-search build, 4,496-byte trusted-generated build, 4,656-byte compact-UI build and 4,816-byte original release remain historical baselines. The terminal-only capacity proof remains safe under the documented 523-slot upper bound; reference builds retain defensive count checks. This unifies the terminal's human-side legal-action-existence check and CPU first-legal-action search. See [terminal implementation and instructions](terminal/README.md) and the [terminal development log](terminal/DEVELOPMENT-LOG.md).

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

See [the record definition](docs/record-definition.md), [the active 100-byte target](docs/100-byte-target.md), [the historical 300-byte target](docs/300-byte-target.md), [the historical 100-byte platform decision](docs/100-byte-target.md), [the chronological development log](docs/development-log.md), and the [preserved experiment-branch index](docs/experiment-branches.md).
