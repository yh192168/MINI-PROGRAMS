# Program catalogue

Every directory in this catalogue is an independent Guinness-oriented project. The final goal is to propose and submit an individually defined record for each project and seek official Guinness World Records recognition.

| ID | Program | Category | Work directory | Status |
|---|---|---|---|---|
| shogi | Japanese Shogi | Board game | [shogi](shogi/README.md) | Active; complete project migrated here |
| othello | Othello / Reversi | Board game | [othello](othello/README.md) | 1,000 B freestanding Linux move selector |
| chess | Chess | Board game | [chess](chess/README.md) | Legal-move baseline |
| pong | Pong | Computer game | [computer-game/pong](computer-game/pong/README.md) | 1,728 B freestanding Linux TTY game |\n| fps-maze | First-person light maze | Computer game | [computer-game/fps](computer-game/fps/README.md) | Reference game; compact build in progress |\n| standalone-executable | Standalone executable | Executable format | [standalone-executable](standalone-executable/README.md) | NASM ELF candidate; size pending CI |

Each project maintains its own rules contract, readable reference, tiny implementation, tests, size report, prior-art research, and proposed Guinness record definition. The series website and shared policies remain under `site/` and `docs/`.

## Development targets

- Default to static files and standard compiler/assembler tools.
- Avoid package-manager installs and heavyweight frameworks in the production build.
- Minimize the executable format, loader, system interface, and runtime dependencies.
- Retain a readable reference and independent verifier so binary-size reductions remain trustworthy.

`make build`, `make test`, and `make size` run the project collection. Use `make -C shogi test` to test Shogi alone.
