# Shogi — MINI-PROGRAMS

**Maintainer: YH192-Studio**  
**Final objective: propose a Guinness World Records title for this project and seek official recognition.**

This is the continuation of the original MINI-SHOGI project. The C11 reference engine, tests, size experiments, DOS COM assembly, measurement scripts, research, and chronological development log now live together under this directory.

## Project status

The readable C11 reference implements standard Shogi movement, captures, promotion, drops, king safety, nifu, dead-rank restrictions, uchifuzume, checkmate, the documented USI subset, and repetition/perpetual-check detection. Entering-king and 500-move impasse checks are partial; full tournament adjudication and complete USI compatibility are not claimed. The engine uses deterministic first-legal-action selection, not strategic search.

### Verified size profiles

| Profile | Size | Scope |
|---|---:|---|
| Linux x86-64 freestanding playable-engine profile | **13,000 B** | Standard-start replay; excludes history and move-number adjudication |
| DOS COM standard-start move generator | **209 B** | NASM 3.01; initializes start position and emits 30 pseudo-legal board-move pairs |
| DOS COM RAM-input move generator | 145 B | NASM 3.01; caller-supplied mailbox + side; pseudo-legal board moves |
| DOS COM normalized sparse-list generator | **134 B** | NASM 3.01; caller-normalized board + own-piece address list; pseudo-legal board moves |

The 134 B, 145 B, and 209 B files are narrow assembly experiments, **not playable Shogi programs**. They do not implement drops, promotion choice, self-check filtering, uchifuzume, or a complete game. Do not compare their byte counts with the 13,000 B playable profile as equivalent functionality.

The 134-byte profile is deliberately a narrower interface than the 145-byte profile: the caller must encode own pieces as 1..14, opponents as 81h..8Eh, mirror White-to-move boards vertically, and provide a zero-terminated list of 16-bit addresses for the side-to-move pieces at DS:1100h. The board remains at DS:1000h; the move-pair output remains at ES:1200h. It requires DS=SS=ES and DF=0. The default NASM and `-Ox` images are identical, SHA-256 `d367eced8fd344f03532edcf6ea8c9699bc891b2048fe0079f3979a269af9f2b`, and both pass 69 independent Unicorn board cases (run 51875267722). It is a pseudo-legal board-move generator, not a complete Shogi game engine.

An earlier build of the unchanged RAM-input source measured 152 B with a different NASM toolchain. The current CI pins NASM 3.01 and reproduces 145 B. The 152-byte result remains in the chronological log as a historical measurement, not the current best. Its SHA-256 is `31b9f209f283902b1a9597abb49308ad6d9f20c1d6bf4b76a902587c85461fc8`. The standard-start 209 B image hash is `441da293fb498345ef9f8c63eebc36c2dd240b965a30e9582f63fe66ea9796c5`.

**The active size objective is 100 bytes. The current smallest verified DOS COM candidate is 134 bytes when the caller supplies a normalized board and a sparse own-piece address list; the more general RAM-input interface remains 145 bytes.** The 100-byte target has not yet been reached and is not a verified or Guinness-approved record. See `docs/100-byte-target.md` and `docs/size-measurement.md` for the precise contracts, platforms, build flags, hashes, and tests.

## Build and verify

From the repository root:

```sh
make shogi
make shogi-test
make shogi-size
```

Or enter this directory:

```sh
make
make test
make size
```

The normal C build needs a C11 compiler. The DOS COM experiment additionally uses NASM. Independent DOS execution tests use Python and Unicorn; those are verification dependencies, not runtime dependencies of the COM binary.

## Layout

- `src/` — C11 reference and freestanding runtime profiles
- `tests/` — rule, protocol, and independent verification
- `dos8086/` — flat-binary x86 assembly candidates
- `bench/` — reproducible executable-size experiments
- `docs/` — Shogi rules, protocol, record definition, and development history

All Shogi implementation files are inside `programs/shogi/`. The project-wide website and shared Guinness strategy remain at repository level.

## Guinness objective

This is one independent record project in MINI-PROGRAMS. Its record title, supported rules, executable format, target platform, byte-counting method, and evidence requirements must be proposed and accepted by Guinness before an official attempt is described as approved. No official Shogi record is claimed.

See [the record definition](docs/record-definition.md), [the 100-byte platform decision](docs/100-byte-target.md), [the chronological development log](docs/development-log.md), and the [preserved experiment-branch index](docs/experiment-branches.md).
