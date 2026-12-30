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
| DOS COM RAM-input move generator | **145 B** | NASM 3.01; caller-supplied mailbox board; pseudo-legal board moves |
| DOS COM minimum interaction prototype | **288 B** | NASM 3.01; reduced-rule human input/computer reply; not standard Shogi |
| DOS COM input-checked prototype | **289 B** | v8; rejects empty source squares; reduced rules |
| DOS COM side-checked prototype | **299 B** | v11; rejects empty sources and human attempts to move opponent-side pieces; reduced rules |
| DOS COM multi-check prototype | **307 B** | v13; also rejects friendly-occupied destinations; reduced rules |
| DOS COM movement-geometry prototype | **475 B** | v3 historical candidate; pseudo-legal movement vectors and sliding rays; reduced rules |
| DOS COM current reduced-rule interaction profile | **276 B** | v83; use DI as board cursor and BP as target pair to shorten 8086 memory operands; inherits v63 32-KiB memory requirement; reduced rules |
| DOS COM no-gain alternative | 276 B | v84; alternate coordinate-output register handoff, tested but same size as v83 |
| DOS COM preceding reduced-rule interaction profile | 278 B | v82; share two coordinate conversions via CX=2 loop |
| DOS COM preceding reduced-rule interaction profile | 281 B | v79; share move-generator success/failure RET via OF-preserving fallthrough |

| DOS COM no-gain alternative | 281 B | v80; INC-based sentinel/empty classifier; same size, verified own-blocker and sentinel-edge tests |
| DOS COM preceding reduced-rule interaction profile | 282 B | v76; reverse piece-code offsets and reuse final direction terminator as empty sentinel; inherits v63 32-KiB memory requirement; reduced rules |
| DOS COM preceding reduced-rule interaction profile | 283 B | v75; reuse executed ADD opcode 05h as input-buffer maximum; remove standalone max byte |
| DOS COM preceding reduced-rule interaction profile | 284 B | v74; share Pawn/Silver and Lance/Rook vector suffixes; end-of-image input buffer |

| DOS COM preceding reduced-rule interaction profile | 286 B | v73; share Lance/Rook vector suffix; move input buffer to end of image |
| DOS COM preceding reduced-rule interaction profile | 287 B | v72; remove redundant CH clear under DOS CX-preservation contract; inherits v63 32-KiB memory requirement; reduced rules |
| DOS COM preceding reduced-rule interaction profile | 289 B | v71; use INC BP overflow as the no-move status; inherits v63 32-KiB memory requirement; reduced rules |
| DOS COM preceding reduced-rule interaction profile | 290 B | v69; reuse DI=board+100 from the zero-fill loop; inherits v63 32-KiB memory requirement; reduced rules |
| DOS COM no-gain alternative | 290 B | v70; INC/DEC square-state detection; same size as v69, verified alternative; not a new minimum |
| DOS COM preceding reduced-rule interaction profile | **293 B** | v68; skip clearing back ranks and derive complemented top rank from FFh; inherits v63 32-KiB memory requirement; reduced rules |
| DOS COM preceding reduced-rule interaction profile | **295 B** | v66; remove unreachable promoted-piece vectors and compact bishop/rook type indices; inherits v63 32-KiB memory requirement; reduced rules |
| DOS COM preceding reduced-rule interaction profile | 303 B | v65; reuse DI after pawn-rank initialization; inherits v63 32-KiB signed-boundary scan requirement; reduced rules |
| DOS COM current reduced-rule interaction profile | **305 B** | v63; page-aligned 256-byte signed-boundary scan; 32-KiB DOS segment-memory requirement; reduced rules |
| DOS COM rejected size-only experiment | 304 B | v64; one-step ray count becomes 9; fails 5i-to-5a king-move regression; not a valid result |
| DOS COM rejected size-only experiment | 294 B | v67; fixed FFFFh coordinate target prevents all CPU replies; not a valid result |
| DOS COM preceding reduced-rule interaction profile | 309 B | v61; bounded 4-character buffered input reuses consumed back-rank data; inherits v60's complemented CPU-piece encoding; reduced rules |
| DOS COM preceding reduced-rule interaction profile | 309 B | v60; complemented CPU-piece encoding enables branch-free direction reversal; reduced rules |
| DOS COM preceding reduced-rule interaction profile | 311 B | v59; ray termination via the loop counter; reduced rules |
| DOS COM preceding reduced-rule interaction profile | 315 B | v58; one-byte RET through DOS COM startup termination word; reduced rules |
| DOS COM preceding reduced-rule interaction profile | 316 B | v56; two-coordinate output loop and proven zero-CH counter setup; reduced rules |
| DOS COM preceding reduced-rule interaction profile | 317 B | v55; shared coordinate-output loop; reduced rules |
| DOS COM current reduced-rule interaction profile | **319 B** | v54; inline one-use output routine; reduced-rule movement game |
| DOS COM preceding reduced-rule interaction profile | 323 B | v53; redundant carry-clear removal; reduced rules |
| DOS COM preceding reduced-rule interaction profile | 324 B | v52; inline coordinate-parser and board-update helpers; reduced rules |
| DOS COM preceding reduced-rule interaction profile | 325 B | v50; paired-rank initialization using post-STOSB DI offsets; reduced rules |
| DOS COM preceding reduced-rule interaction profile | 331 B | v49; shared pawn-rank initialization; reduced rules |
| DOS COM preceding reduced-rule interaction profile | 332 B | v48; shared back-rank initialization; reduced rules |
| DOS COM preceding reduced-rule interaction profile | 336 B | v46; mirrored mailbox columns and combined 16-bit coordinate conversion; reduced rules |
| DOS COM preceding reduced-rule interaction profile | 340 B | v45; mirrored mailbox columns; reduced rules |
| DOS COM ASCII-board prototype | **583 B** | v3 plus 9×9 plain-text board, coordinate labels and side-coded pieces; reduced rules |

The freestanding 5,264 B Linux ELF is a separate playable-engine profile. It uses direct Linux x86-64 syscalls and has no libc or dynamic-loader dependency. It accepts the standard-start USI workflow and filters legal moves; it does not load arbitrary SFEN positions, maintain in-process repetition history, or track move numbers. Its 5,264-byte size is therefore not the same contract as a general-purpose full-SFEN USI engine. The 5,264 B candidate, SHA-256 `b76f0132746714904fd0315b06fccc57cb32df258a0d54c2a4fba2010990f548`, passed the freestanding protocol tests in [GitHub Actions run #51913014049](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51913014049). It is 8 bytes smaller than the prior 5,272 B candidate.

The 145 B and 209 B files are narrow assembly experiments, **not playable Shogi programs**. The 288 B v4 file is the smallest reduced-rule interaction prototype; it trusts the human move and does not validate movement geometry. The 289 B v8 adds empty-source rejection, the 299 B v11 also rejects human attempts to move opponent-side pieces, and the 307 B v13 additionally rejects friendly-occupied destinations. These candidates passed their recorded interaction tests in [DOS CI run 52043824001](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52043824001). The 475 B v3 prototype validates pseudo-legal piece movement and sliding rays and is 11 B smaller than the previous 486 B movement-geometry baseline; both the default NASM build and `-Ox` build pass the fixed interaction test. The 583 B display variant adds a 9×9 ASCII board and coordinate labels and also passed its display/interaction test in [DOS CI run 52087554978](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52087554978). Both discard captures instead of adding pieces to hands, and do not implement promotion, drops, nifu, dead-rank restrictions, king safety, checkmate or repetition. None of these DOS prototypes is **standard Shogi**. Do not compare their byte counts with the 4,144 B Linux human-playable standard-start profile as equivalent functionality. Details, hashes and per-version contracts are in [the DOS COM experiment notes](dos8086/README.md).

An earlier build of the unchanged RAM-input source measured 152 B with a different NASM toolchain. The current CI pins NASM 3.01 and reproduces 145 B. The 152-byte result remains in the chronological log as a historical measurement, not the current best. Its SHA-256 is `31b9f209f283902b1a9597abb49308ad6d9f20c1d6bf4b76a902587c85461fc8`. The standard-start 209 B image hash is `441da293fb498345ef9f8c63eebc36c2dd240b965a30e9582f63fe66ea9796c5`.

**The active target is now 100 bytes for a caller-board DOS COM move-selector component; it has not been achieved or independently verified yet.** This is a component target, not a complete playable Shogi game. The smallest artifact is 288 B but has no move-input validation. The smallest with empty-source rejection is 289 B; the smallest with both empty-source and opponent-side-source rejection is 299 B. The broadest tested input-sanity checks are in v13 at 307 B. None validates standard movement geometry or implements the remaining standard rules. The smallest verified human-playable standard-start terminal game remains the 4,144-byte Linux terminal game. The 100-byte component experiment is historical; its 145-byte result is only a pseudo-legal move generator. See `docs/100-byte-target.md` for the active 100-byte component contract and `docs/300-byte-target.md` for the historical human-playable target.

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
- `bench/` — reproducible executable-size experiments
- `docs/` — Shogi rules, protocol, record definition, and development history
- `terminal/` — minimal human game and executable-size experiments

All Shogi implementation files are inside `programs/shogi/`. The project-wide website and shared Guinness strategy remain at repository level.

## DOS COM reduced-rule interaction result

The current minimum-size DOS profile is the **325-byte 8086 COM v50**. It was
built with NASM 3.01; default and `-Ox` builds are byte-identical and pass
the DOS interaction suite in [CI run 52257518527](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52257518527).
Its SHA-256 is
`0c7f67a3b165447db7d9b03c9bad1dcca784732a1e3d37de0eb1c5b233c75ce4`.

v50 inherits v48's shared back-rank initialization, v49's combined pawn-rank
initialization, v46's mirrored internal mailbox file direction, and its
combined 16-bit coordinate arithmetic. Instead of maintaining independent
BX pointers to the upper-side rows, it uses the automatically advanced DI
pointer after STOSB: `[DI-81]` reaches the upper-side back rank and `[DI-41]`
reaches the upper-side pawn rank. This saves six bytes versus v49 and seven
versus v48 while retaining standard USI coordinates.

Regression tests cover pawn movement, edge files, king movement, initial
rook/bishop placement, bishop diagonal movement, invalid file input, and
mailbox boundaries.

This remains a reduced-rule human-input / deterministic-CPU-reply prototype:
it validates pseudo-legal movement geometry and sliding rays, but discards
captures and does not implement promotion, hands/drops, nifu, dead-rank
restrictions, king safety/check evasion, pawn-drop mate, checkmate adjudication,
or repetition. The 331-byte v49, 332-byte v48, 336-byte v46, 340-byte v45
and 406-byte v22 are historical milestones. None is equivalent to the
4,144-byte Linux terminal profile, which has a much broader standard-rule
implementation. The 335-byte v47 size-only experiment was rejected because
the CPU failed to make replies; it is excluded from the CI acceptance matrix.

The chronological per-version changes and byte counts are recorded in the
[DOS COM development log](dos8086/DEVELOPMENT-LOG.md).

## Minimum-size executable platform

The current size-optimization priority is flat DOS COM, starting with strict 8086 assembly and NASM. The platform choice and measurement rules are documented in [executable platform selection](docs/executable-platform.md). Linux ELF remains a separate portability/playability profile; it is not the primary target for the current minimum-byte experiments.

## Guinness objective

This is one independent record project in MINI-PROGRAMS. Its record title, supported rules, executable format, target platform, byte-counting method, and evidence requirements must be proposed and accepted by Guinness before an official attempt is described as approved. No official Shogi record is claimed.

See [the record definition](docs/record-definition.md), [the active 100-byte target](docs/100-byte-target.md), [the historical 300-byte target](docs/300-byte-target.md), [the historical 100-byte platform decision](docs/100-byte-target.md), [the chronological development log](docs/development-log.md), and the [preserved experiment-branch index](docs/experiment-branches.md).
