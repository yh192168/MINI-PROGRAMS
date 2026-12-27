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
search or evaluate strategy. The board and hands are plain ASCII. Hand entries are compact (for example, `B:P1L1`); the runtime prompt is `> ` and computer replies are prefixed with `CPU:`.

The executable is freestanding and uses Linux x86-64 read/write/exit syscalls. The current guarded-trusted-move build is **4,624 bytes** after stripping and removing non-loadable section metadata (GCC 15.2.0, Ubuntu 26.04, x86-64; `-Oz -flto -fno-tree-dominator-opts -fno-tree-tail-merge`; `MINI_SHOGI_TRUST_GENERATED_MOVES`; `terminal/elf-x86_64.ld`). The ordinary `make terminal-size` build produced SHA-256 `d4041d30a08caacce39191a25948c4f46cb677c5ed3dd081bae5ffc5663fba43`; it passed tests before and after stripping in [CI run 52047429711](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52047429711). The size-matrix trusted candidate also measured 4,624 bytes (SHA-256 `ff2fa517678571926529b98fffc47a9eeb133cb7e843c07f9ec254c4f7b1e686`). This is 192 bytes (3.99%) below the previously published 4,816-byte baseline.
The rules implementation is shared with the C reference engine. This compact
profile starts only from the standard position and does not track repetition
or tournament draw adjudication. It is a playable minimal opponent, not a
strong engine or a complete tournament arbiter.

## Size target

The 300-byte complete-game target remains a stretch goal and has not been
reached. The 100-byte DOS COM move-selector is a separate component experiment;
it is not a playable game. See `../docs/300-byte-target.md` and
`../docs/100-byte-target.md` for the separate measurement contracts.
