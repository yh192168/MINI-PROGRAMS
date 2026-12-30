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

The current verified one-load ELF is **4,128 bytes** after stripping and
removing non-loadable section metadata. It uses GCC 15.2.0 on Ubuntu 26.04,
Linux x86-64. The release SHA-256 is
`dc7f02c9c88c946c23898eea41eaa8c5c07a35edc50fccf6c3273cedb331911e`.
GitHub Actions [terminal run #1599](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52685601312)
passed the terminal interaction tests and size matrix. The selected profile
is `gcc-shared-search-mailbox-memset`: it uses the terminal-only
`MINI_SHOGI_ASSUME_MOVE_CAPACITY` proof flag and initializes the 143-byte
mailbox buffer through the existing freestanding `memset` routine.

## GCC vs Clang executable-size cross-check

The terminal size-matrix CI now compares the same stripped, one-load Linux
x86-64 ELF contract under GCC and Clang. Every candidate is passed through the
same `terminal/test.py` interaction suite before its final byte count is
accepted.

| Toolchain profile | Bytes | SHA-256 | Result |
|---|---:|---|---|
| GCC 15.2, shared search + capacity proof + mailbox memset | **4,128** | `dc7f02c9c88c946c23898eea41eaa8c5c07a35edc50fccf6c3273cedb331911e` | Current smallest |
| GCC 15.2, shared search + capacity proof, loop initialization | 4,144 | `da2815fc5e773e73e975e2c729fb4182437d3db30a903f5095e263ddce0efad2` | +16 B |
| Clang 21.1.8, shared search + capacity proof + mailbox memset | 5,238 | `ff8af83b5326f6d01efd59d2c644dcd65403939691dba6d3ee2325733c4e31e7` | +1,110 B |
| Clang 21.1.8, shared search + capacity proof, loop initialization | 5,254 | `44438d582d5fe34004831242cd4f314e24e2f24ce407427be4da3850f74ff23e` | +1,126 B |
| Clang, one-load + shared search | 5,286 | `7f1b63436dd770c13f4aecc1ff1ecae1dff04f0bb3a6d7e01df5c0a8e8c30818` | +1,158 B |
| Clang, trusted generated moves | 5,526 | `b6393f4a02ed5f3932bdf099e8c213b245aa5a37995cda359c37f8592a7fbab9` | +1,382 B |
| Clang, baseline one-load | 5,814 | `9c5cf514c19aabfafcfcefa9ce6d0d437fa569f519346b8b95d459ef527725f5` | +1,670 B |

The Clang comparison used `-Oz`, the same freestanding/no-libc source set,
the same linker script, the same ELF metadata minimizer, and the same
interaction tests. LLVM LTO was not measured in this CI environment because
`ld.lld` was not installed; the workflow reports that as a skipped profile,
not as a failed or tested result.

**Decision:** keep GCC 15.2 for the current release. The GCC `memset`
candidate is 16 bytes smaller than the loop-initialized GCC build. Clang also
benefits from the same change (5,254 to 5,238 bytes), but remains 1,110 bytes
larger than the GCC minimum under this build contract. This is a comparison
of the tested versions and flags, not proof that no other Clang configuration
can do better.

The terminal uses one first-legal-action search routine for two purposes:
it checks for a human-side legal action on a temporary position copy and
selects/applies the computer's first legal action on the live position.
This replaces a separate legal-move-existence search loop. Move generation,
promotion and mandatory-promotion checks, king safety, hand inventory,
drops, nifu, dead-rank restrictions and pawn-drop-mate checks remain active.

The 523-slot generator buffer is proven sufficient: board pseudo-legal destinations are bounded by the full physical piece inventory at 308 (18 pawns×6 + 4 lances×8 + 4 knights×6 + 4 silvers×6 + 4 golds×6 + 2 bishops×20 + 2 rooks×20 + 2 kings×8). Drop candidates are at most 523 (72 pawn + 72 lance + 63 knight + 79 each silver, gold, bishop and rook); the existing rules test explicitly reaches and asserts the 523 maximum. The terminal preconditions also guarantee valid positions and non-null output arrays, so negative generator returns are impossible. The normal generator API and reference builds keep all defensive checks.

The terminal-only build also prechecks human board-move source/destination
pairs against the pseudo-legal generator before using the trusted generated
move path. The normal reference engine does not enable the terminal-only
trusted path. The extended tests reject pseudo-illegal `7g7e`, an unavailable
promotion `7g7f+`, and a pawn drop `P*7f` when no pawn is held, then verify
legal `7g7f`, a computer reply, board/hands and clean exit.

The compact profile starts only from the standard position. It does not load
arbitrary SFEN positions, track repetition/perpetual-check history, or
adjudicate every tournament ending. It is a minimal playable opponent, not
a strong engine or a complete tournament arbiter. It requires the Linux
kernel; it is not a bare-metal executable.

## Recent size comparison

All values below are final stripped one-load Linux x86-64 ELF images. Each
candidate was run through the same interaction test before it was counted.

| Profile | Bytes | SHA-256 prefix / full hash | Result |
|---|---:|---|---|
| GCC 15.2, shared search + capacity proof + mailbox memset | **4,128** | `dc7f02c9c88c946c23898eea41eaa8c5c07a35edc50fccf6c3273cedb331911e` | Current minimum |
| GCC 15.2, shared search + capacity proof, loop initialization | 4,144 | `da2815fc5e773e73e975e2c729fb4182437d3db30a903f5095e263ddce0efad2` | +16 B |
| GCC, shared search, default capacity checks | 4,176 | `e577a0d8a5bec8ddc66a2cc396dba03f33c5292d3281d9e3ddbbd3bf0ad67bc0` | +48 B |
| GCC, shared search + trusted generated moves | 4,208 | `6700d52a10de3b71caed95501837af26d730dbc679db05f008de82f2e907b889` | +80 B |
| GCC, trusted generated moves | 4,496 | `fdb5d98ebf1038b5a1fddcbcdf67744c24110c621d45e6ae0dd4fb0f9bc1cbee` | +368 B |
| GCC, one-load baseline | 4,816 | `8b8c0882d831889790e33953848cb006fe2fd20a1cda63fe745baf0a996caacb` | +688 B |
| Clang, shared search + capacity proof + mailbox memset | 5,238 | `ff8af83b5326f6d01efd59d2c644dcd65403939691dba6d3ee2325733c4e31e7` | +1,110 B |
| Clang, shared search + proven capacity | 5,254 | `44438d582d5fe34004831242cd4f314e24e2f24ce407427be4da3850f74ff23e` | +1,126 B |
| Clang, shared search, default capacity checks | 5,286 | `7f1b63436dd770c13f4aecc1ff1ecae1dff04f0bb3a6d7e01df5c0a8e8c30818` | +1,158 B |
| Clang, trusted generated moves | 5,526 | `b6393f4a02ed5f3932bdf099e8c213b245aa5a37995cda359c37f8592a7fbab9` | +1,398 B |
| Clang, one-load baseline | 5,814 | `9c5cf514c19aabfafcfcefa9ce6d0d437fa569f519346b8b95d459ef527725f5` | +1,686 B |

The Clang comparison used Ubuntu Clang **21.1.8 (6ubuntu1)** with `-Oz`,
the same freestanding source set, linker script, ELF metadata minimizer, and
interaction test. `ld.lld` was not installed in the CI image, so LLVM LTO was
skipped and is not represented as a measured result.

The 4,128-byte release is 16 bytes smaller than the preceding
4,144-byte build. The only source change is the terminal mailbox initialization:
`memset` is reused instead of the explicit 143-byte fill loop. The terminal
capacity proof remains restricted to this release: the independent rules
test reaches and verifies the 523-candidate upper bound. The general reference
engine retains its defensive capacity checks and default initialization path.

**Toolchain decision:** retain GCC 15.2 for this release. The smallest tested
Clang artifact is 1,110 bytes larger under the identical executable contract.
This is a result for the tested versions and flags, not a claim that every
possible Clang configuration is larger.


## Size target

The active component target is 100 bytes for a caller-board DOS COM move
generator; that is not a complete playable Shogi game. The 4,128-byte Linux
ELF is the verified playable baseline. DOS generators are smaller components,
not complete games. See `../docs/100-byte-target.md` and
`../docs/record-definition.md`.
