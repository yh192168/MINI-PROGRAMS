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
| DOS COM standard-start move generator | **209 B** | Initializes start position and emits 30 pseudo-legal board-move pairs |
| DOS COM RAM-input move generator | **152 B** | Receives a caller-supplied mailbox board and emits pseudo-legal board moves |

The 152 B and 209 B files are narrow assembly experiments, **not playable Shogi programs**. They do not implement drops, promotion choice, self-check filtering, uchifuzume, or a complete game. Do not compare their byte counts with the 13,000 B playable profile as equivalent functionality.

The 100-byte objective is an optimization target, not a verified record. See `docs/100-byte-target.md` and `docs/size-measurement.md` for the precise contracts, platforms, build flags, hashes, and tests.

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

See [the record definition](docs/record-definition.md), [the 100-byte platform decision](docs/100-byte-target.md), and [the chronological development log](docs/development-log.md).
