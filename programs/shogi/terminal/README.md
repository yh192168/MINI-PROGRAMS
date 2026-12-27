# MINI-SHOGI terminal player

A text-only, human-versus-computer Shogi game. No GUI, terminal UI library,
C runtime, dynamic library, or external engine is used.

Build on Linux x86-64 with GCC or Clang:

```sh
make terminal-build
./mini-shogi-terminal
```

You play Black. Enter moves in USI square notation, for example `7g7f`,
or drops such as `P*7f`. Add `+` to choose promotion. Enter `q` to quit.
The computer plays White and selects the first legal action; it does not
search or evaluate strategy. The board and hands are plain ASCII.

The executable is freestanding and uses Linux x86-64 read/write/exit syscalls. The current CI-measured stripped ELF is 5,216 bytes (GCC 15.2.0, Ubuntu 26.04, x86-64) using `-fno-tree-dominator-opts`; SHA-256: `dda2986da213e57d52249538d5d69fc4da975b319db9e89197a9c32369efebf6`.
The rules implementation is shared with the C reference engine. This compact
profile starts only from the standard position and does not track repetition
or tournament draw adjudication. It is a playable minimal opponent, not a
strong engine or a complete tournament arbiter.

## Size target

The active stretch target is 300 bytes for a single runnable, human-playable
Shogi executable. This Linux ELF is the verified playable baseline, not the
300-byte result. The DOS COM move generators in `../dos8086/` are smaller
components and are not complete games. See `../docs/300-byte-target.md`.
