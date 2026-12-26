# YH192-Studio — MINI-PROGRAMS

MINI-PROGRAMS is a collection of small, independently verifiable software projects. **The final objective is to submit each project separately to Guinness World Records and seek official recognition for each one.**

The series now has 23 separately scoped projects across board games, arcade games, utilities, algorithms, media, networking, OCR, compression, and bare-metal software. Each project has its own proposed record scope, executable-size measurement, platform constraints, prior-art research, independent tests, and evidence plan. A single overall byte count is not enough: different games and execution contracts are treated as separate record attempts.

## Project website

**[YH192-Studio — MINI-PROGRAMS](https://yh192168.github.io/MINI-PROGRAMS/)**

The site is a static HTML/CSS publication with no frontend framework, package manager, remote script, or runtime JavaScript dependency.

## Projects

| Project | Work directory | Current direction |
|---|---|---|
| Shogi | [programs/shogi](programs/shogi/README.md) | Full-rules baseline; active 8086 size optimization |
| Calculator | [programs/calculator](programs/calculator/README.md) | C baseline plus 540 B NASM Linux ELF development candidate; DOS COM comparison started |
| Othello | [programs/othello](programs/othello/README.md) | 54 B DOS COM selector and separate Linux ELF profiles |
| Chess | [programs/chess](programs/chess/README.md) | Full legal-move baseline; 4,184 B ELF optimization candidate |
| Pong | [programs/computer-game/pong](programs/computer-game/pong/README.md) | Playable terminal game; 1,608 B ELF optimization candidate |
| Standalone executable | [programs/standalone-executable](programs/standalone-executable/README.md) | 512 B BIOS boot sector |
| Tetris | [programs/tetris](programs/tetris/README.md) | Playable terminal reference engine and rule tests |
| Tic-Tac-Toe | [programs/tic-tac-toe](programs/tic-tac-toe/README.md) | Two-player rules core |
| Connect Four | [programs/connect-four](programs/connect-four/README.md) | Gravity board and win detection |
| Nim | [programs/nim](programs/nim/README.md) | Optimal single-pile strategy |
| Game of Life | [programs/life](programs/life/README.md) | Finite-grid cellular automaton |
| Maze Generator | [programs/maze-generator](programs/maze-generator/README.md) | Seeded perfect-maze generation |
| Music Player | [programs/music-player](programs/music-player/README.md) | DOS PC-speaker/PIT melody sequencer |
| Image Viewer | [programs/image-viewer](programs/image-viewer/README.md) | PPM P6 to ANSI true-colour terminal |
| HTTP Server | [programs/web-server](programs/web-server/README.md) | Loopback-only static HTTP responder |
| Typing Game | [programs/typing-game](programs/typing-game/README.md) | Accuracy and WPM scoring core |
| Sudoku | [programs/sudoku](programs/sudoku/README.md) | Validator and backtracking solver |
| Arcade Shooter | [programs/shooter](programs/shooter/README.md) | Abstract, non-graphic grid game |
| Password Generator | [programs/password-generator](programs/password-generator/README.md) | Unbiased 62-character selection core |
| 3×5 OCR | [programs/ocr](programs/ocr/README.md) | Fixed-font decimal digit recognition |
| Tiny Chatbot | [programs/chat-ai](programs/chat-ai/README.md) | Deterministic keyword chatbot; not an LLM |
| File Compressor | [programs/file-compressor](programs/file-compressor/README.md) | Lossless run-length encoding |
| Minimal BIOS Monitor | [programs/operating-system](programs/operating-system/README.md) | Bootable 512 B BIOS command-monitor prototype |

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
make -C programs all-new-projects-build  # Build newly started runtime projects
make -C programs all-new-projects-test   # Run tests for all 17 new projects
```

See [the record strategy](docs/record-strategy.md), [measurement policy](docs/measurement-policy.md), and [project registry](programs/registry.json).
