# YH192-Studio — MINI-PROGRAMS

MINI-PROGRAMS is a collection of small, independently verifiable software projects. **The final objective is to submit each project separately to Guinness World Records and seek official recognition for each one.**

The series includes Shogi, Othello, Chess, computer games such as Pong, and independent BIOS-bootable programs. Each project has its own proposed record scope, executable-size measurement, platform constraints, prior-art research, independent tests, and evidence plan. A single overall byte count is not enough: different games and execution contracts are treated as separate record attempts.

## Project website

**[YH192-Studio — MINI-PROGRAMS](https://yh192168.github.io/MINI-PROGRAMS/)**

The site is a static HTML/CSS publication with no frontend framework, package manager, remote script, or runtime JavaScript dependency.

## Projects

| Project | Work directory | Current direction |
|---|---|---|
| Shogi | [programs/shogi](programs/shogi/README.md) | Full rules baseline, freestanding engine, 209 B / 145 B DOS COM candidates; 100 B target |
| Calculator | [programs/calculator](programs/calculator/README.md) | 880 B freestanding Linux x86-64 four-operation candidate |
| Othello | [programs/othello](programs/othello/README.md) | 57 B DOS COM position selector; 520 B compact Linux ELF profile |
| Chess | [programs/chess](programs/chess/README.md) | Legal-move opponent and executable minimization |
| Pong | [programs/computer-game/pong](programs/computer-game/pong/README.md) | Complete terminal game and tiny runtime experiments |
| Tetris | [programs/computer-game/tetris](programs/computer-game/tetris/README.md) | Complete terminal game; tested rule kernel and size-minimization baseline |
| Standalone executable | [programs/standalone-executable](programs/standalone-executable/README.md) | 512 B BIOS boot image; 14 B direct-VGA code, 9 B BIOS teletype alternative |

## Verified binary packages

The six implemented projects now have separate ZIP packages containing the verified executable, source, tests, build script, manifest, and SHA-256 checksums. The release also includes one combined package.

**[Download all packages — GitHub Release](https://github.com/yh192168/MINI-PROGRAMS/releases/tag/smallest-candidates-v1.0.0)**  
See [package index and rebuild instructions](packages/README.md), [release manifest](packages/manifest.json), and [release notes](packages/RELEASE_NOTES.md).

Rebuild and test all packages locally with `make packages` (NASM, a GCC-compatible compiler, Python 3, Unicorn, and ZIP required).

## Common engineering policy

1. **One project, one record proposal.** Each entry needs its own title definition, scope, prior-art comparison, and evidence.
2. **Minimize the whole delivery chain.** Reduce executable bytes, binary format overhead, runtime dependencies, build steps, toolchain requirements, and development-environment setup.
3. **Preserve correctness.** Keep independent reference implementations and tests even when the release candidate is written in assembly or raw machine code.
4. **Publish exact conditions.** CPU, operating system, ABI, loader, input/output, RAM, runtime services, toolchain, flags, hashes, and unsupported features must be explicit.
5. **Do not claim certification prematurely.** A project candidate, a submitted application, an approved title, and an officially certified record are different states.

## Minimal development environment

The repository uses static source files and ordinary platform tools. The website requires no build step. Each project should use the fewest practical compiler or assembler dependencies. Expensive or heavyweight tools are confined to verification tasks; they are not silently included in the executable-size claim.

## Build commands

```sh
make shogi          # Build the Shogi reference executable
make shogi-test     # Run the Shogi correctness suite
make shogi-size     # Measure Shogi executable profiles
make programs-test  # Test all active projects
make programs-size  # Measure active project baselines
make standalone-build # Build BIOS boot-sector profiles
make standalone-test  # Test both standalone profiles
make standalone-size  # Report full image and code sizes
```

See [the record strategy](docs/record-strategy.md), [measurement policy](docs/measurement-policy.md), and [project registry](programs/registry.json).
