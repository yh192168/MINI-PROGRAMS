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
| Linux i386 overlapped-header ELF32 text-only human game | **3,788 B** | Smallest tested; header overlap + packed structs + shared glyph/drop names; Linux-specific PHDR at file offset 32 |
| Linux i386 ELF32 freestanding text-only human game | **3,808 B** | Conventional sectionless ELF32; GCC 15.2.0 `-m32 -march=i386 -Oz -flto -fpack-struct`, 4-byte internal stack boundary, bounded hand-count output |
| Linux x86-64 ELF64 freestanding text-only human game | **4,128 B** | Human vs computer, ASCII board/hands, USI move input; shared legal-action search and compact startup; GCC 15.2.0 one-load trimmed ELF |
| DOS COM standard-start move generator | **209 B** | NASM 3.01; initializes start position and emits 30 pseudo-legal board-move pairs |
| DOS COM first-move selector, self-initializing entry profile | **74 B (DF=0)** / 75 B (DF-independent) | Compact Pawn/Lance class ABI; component only, not a playable game |
| Z80 precomputed-target scan helper | **9 B** | Caller provides expanded candidate targets; scan code only; not a move generator or game |
| Z80 raw-binary single-source selector, zero-empty ABI | **20 B** | 10 B code + 10 B direction data; caller selects source/list; not a game |
| MOS 6502 raw-binary single-source selector | **28 B** | 18 B code + 10 B direction data; caller selects source/list; not a game |
| SM83/Game Boy raw-binary single-source selector | **20 B** | 10 B code + 10 B direction data; helper only, not full ROM (21 B predecessor) |
| Z80 raw-binary single-source selector | **21 B** | 11 B code + 10 B direction data; caller selects source/list; not a game |
| Intel 8080 raw-binary single-source selector | **22 B** | 12 B code + 10 B direction data; caller selects source/list; not a game |
| DOS COM generic direction-mask selector | **27 B** | Caller supplies source and 10-bit direction mask; CX result ABI; not a game |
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

**The original 100-byte DOS COM entry-point milestone has been surpassed: a 74-byte entry profile is now verified when DF=0 on entry; the 75-byte profile remains the DF-independent variant. The 61-byte full-board COM payload is a separate register-preloaded entry ABI, and its next target remains 60 bytes. The 20-byte Z80 and SM83 direction-list images, plus the 22-byte Intel 8080 image, are selected-source subroutines whose caller supplies the source and vector list. The 9-byte Z80 helper is narrower still: it scans caller-precomputed target addresses and does not generate Shogi moves. The 27/45-byte 8086 images are register-preloaded COM payloads whose caller-side source selection or mask preparation is excluded.** This is a component target, not a complete playable Shogi game. The smallest artifact is 288 B but has no move-input validation. The smallest with empty-source rejection is 289 B; the smallest with both empty-source and opponent-side-source rejection is 299 B. The broadest tested input-sanity checks are in v13 at 307 B. None validates standard movement geometry or implements the remaining standard rules. The smallest tested human-playable standard-start terminal file is the 3,788-byte Linux-specific overlapped-header ELF32; the conventional ELF32 version is 3,808 bytes and the x86-64 alternative is 4,128 bytes. The 100-byte milestone has been reached by a separate narrow selector component; its 145-byte result is a general pseudo-legal move generator. See [the cross-architecture microcomponent matrix](docs/microcomponent-size-matrix.md) for exact helper ABIs, and [the Intel 8080 helper notes](i8080/README.md) for the 22-byte 8080 port, [the 8086 100-byte track](docs/100-byte-target.md) for the separate 75-byte entry and 61-byte full-board profiles, and [the historical 300-byte target](docs/300-byte-target.md) for the reduced-rule interaction experiments.

### Cross-architecture microcomponents

The smallest verified **direction-list, selected-source** helper is 20 bytes on both Z80 and SM83; the prior SM83 version is 21 bytes, and the prior Z80 80h-empty version is 21 bytes. The Intel 8080 translation measures 22 bytes under the same direction-list design. A separate 9-byte Z80 helper scans a list of already-computed target addresses, but source selection, move geometry and list construction are external, so it is not a smaller equivalent of the 20-byte direction-list selector. These helpers do not reduce the 61-byte/74-byte/75-byte 8086 full-board profiles, whose contracts include scanning the mailbox for a source piece.

### Text-only human game

The smallest tested freestanding text-only human game is a **3,788-byte Linux/i386 overlapped-header ELF32** (SHA-256 `2911daa8b466477719835337b7ab7be467b25858949dc5bedc56e57cf3c3dec5`). It combines GCC `-march=i386 -fpack-struct`, the overlapping PT_LOAD header at file offset 32, reordered two-byte Move layout (`from:7`, `promote:2`, `to:7`), algebraic mailbox index, bitwise glyph conversion, bounded hand-count formatting (0..18), passed input length, direct glyph lookup for valid piece codes, reuse of the glyph-name table for drop parsing, and direct reuse of the generated Move matching the user's from/to coordinates. The same candidate was independently built by the Makefile and size matrix, and passed terminal interaction, hand-count, glyph-mapping, and all-seven-drop parser tests in [CI run 52776100585](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52776100585). This is deliberately non-canonical and Linux-loader-specific; see `terminal/README.md`. The conventional ELF32 fallback is **3,808 bytes**, SHA-256 `2c3af731d14abd0f07d722f65b51767f4c20a48ff0b4261b9e054c521bb4715b`; it uses GCC 15.2.0 with `-m32 -march=i386 -Oz -flto -fpack-struct`, a 4-byte stack boundary, and the same terminal-specific hand-count bound. Both i386 files require Linux IA32 compatibility when run on an x86-64 kernel; neither is a macOS or ARM binary. The x86-64 alternative remains **4,128 bytes**, SHA-256 `0cdf177014c62ac502c0a4027c7200ded631d4eba9edc9281754c1b16d5316c2`. The default `terminal-build` remains x86-64. This unifies the terminal's human-side legal-action-existence check and CPU first-legal-action search. The earlier 4,176-byte default-GCC shared-search build, 4,208-byte shared-search build, 4,496-byte trusted-generated build, 4,656-byte compact-UI build and 4,816-byte original release remain verified historical baselines. The terminal-only capacity flag is safe under the documented 523-slot upper bound; reference builds retain defensive count checks. The selected build removes both prior experimental GCC flags, which made the linked output 32 bytes larger. See [terminal implementation and instructions](terminal/README.md) and the [terminal development log](terminal/DEVELOPMENT-LOG.md).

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

See [the record definition](docs/record-definition.md), [the active 60-byte preloaded-payload target](docs/100-byte-target.md), [the historical 300-byte target](docs/300-byte-target.md), [the historical 100-byte platform decision](docs/100-byte-target.md), [the chronological development log](docs/development-log.md), and the [preserved experiment-branch index](docs/experiment-branches.md).
