# MINI-SHOGI terminal player

A text-only, human-versus-computer Shogi game. No GUI, terminal UI library,
C runtime, dynamic library, or external engine is used.

Build on Linux x86-64 with GCC 15.2 or a compatible GCC release:

```sh
make terminal-build
./mini-shogi-terminal
```

You play Black. Enter moves in USI square notation, for example `7g7f`,
or drops such as `P*7f`. Add `+` to choose promotion. Enter `q` to quit.
The computer plays White and selects the first legal action; it does not
search or evaluate strategy. The compact board and hands are plain ASCII.

The freestanding executable uses Linux x86-64 read/write/exit syscalls. The
current verified one-load ELF is **4,656 bytes** after stripping and removing
non-loadable section metadata. Toolchain: GCC 15.2.0 on Ubuntu 26.04, x86-64.
The release SHA-256 is
`4eca752cff75d831d8bd90749305044e18a83b8c81d8013792e8630fa2fa7cbf`.
GitHub Actions [run 52062239445](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52062239445)
passed the exact interaction test after stripping and the executable-size
matrix. The best matrix profile was `gcc-one-load-no-tail`, also 4,656 bytes.

The rules implementation is shared with the C reference engine. This compact
profile starts only from the standard position and does not track repetition
or tournament draw adjudication. It is a playable minimal opponent, not a
strong engine or a complete tournament arbiter.

## Size target

The active stretch target is 300 bytes for a single runnable, human-playable
Shogi executable. This Linux ELF is the verified playable baseline, not the
300-byte result. The DOS COM move generators in `../dos8086/` are smaller
components and are not complete games. See `../docs/300-byte-target.md`.
