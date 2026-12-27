# Human-playable Shogi executable minimization

**Track:** complete text-only human-versus-computer Shogi program  
**Status:** active engineering track; Guinness title and measurement rules are not approved.

## Objective

Minimize the final runnable executable file that lets a human play Shogi against a computer from the standard initial position. The program must maintain the board and both hands, accept human moves, reject illegal moves, and produce a legal computer reply. A deterministic first-legal-action policy is sufficient; strategic search is not required. The user interface is plain terminal text. No GUI toolkit, C runtime, dynamic library, or external move engine may be required.

This track is separate from the 100-byte DOS COM move-selector experiment. A caller-board move selector is a component, not a complete playable game. It is also separate from reduced-rule DOS COM interaction prototypes.

## Verified measurements

| Candidate | Size | Format and scope | Evidence |
|---|---:|---|---|
| Earlier Linux terminal baseline | 4,816 B | One-load, stripped ELF64; human vs computer | Historical baseline |
| Guarded trusted-move terminal candidate | **4,624 B** | One-load, stripped ELF64; standard-start text game | GitHub Actions run [52047429711](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52047429711) |

The 4,624-byte normal Makefile build has SHA-256:

`d4041d30a08caacce39191a25948c4f46cb677c5ed3dd081bae5ffc5663fba43`

The size-matrix candidate at the same size has SHA-256:

`ff2fa517678571926529b98fffc47a9eeb133cb7e843c07f9ec254c4f7b1e686`

The measured reduction from 4,816 to 4,624 bytes is 192 bytes, or 3.99%. Run 52047429711 built, tested, stripped, tested again, and measured the terminal executable. The size-matrix job also tested every measured candidate after stripping. The terminal tests at that revision verified a legal human opening move, a computer reply, and rejection of illegal movement geometry, opponent-side source squares, and same-square moves.

These are the last fully verified file-size measurements. Later changes on the draft optimization branch—shared first-legal-action search, optional in-place legal-drop rollback, smaller text buffers and prompt strings, compact board/hand notation, direct-length output, single-write output, a 10-column one-sentinel mailbox, bulk mailbox initialization, three table-driven move-generator encodings and a unified mailbox move emitter, 32-bit ELF support, and additional compiler variants—are experiments until their own CI runs finish successfully.

## Rule and interface contract

The playable build uses the standard 9×9 starting position and the shared C reference engine's move-generation and legality code. Human board moves are checked against generated pseudo-legal moves before the private trusted-move build path is used. Promotion choice and mandatory promotion are validated by the legal-move path. Drops use the separate validation path for hand ownership, nifu, dead-rank restrictions, king safety, and pawn-drop mate. The computer chooses the first legal board move or drop.

The compact terminal profile has explicit limitations:
- It begins at the standard initial position; it does not load arbitrary SFEN positions.
- It does not maintain repetition history or adjudicate tournament draw rules.
- The computer does not search or evaluate strategic strength.
- It is a playable minimal opponent, not a full tournament arbiter or a fully USI-compatible engine.

Any later size claim must retain the same behavior contract unless the changed scope is explicitly reported. The 288–307-byte DOS COM prototypes omit major standard Shogi rules and must never be compared as equivalent complete games.

## Build and measurement

The verified target is Linux x86-64, freestanding, statically linked, with one PT_LOAD segment. The build uses GCC 15.2.0 on Ubuntu 26.04, `-Oz -flto`, no libc, and a custom linker script. The final metric is the byte length after symbol stripping and removal of non-loadable ELF section metadata. The exact executable is run through the terminal interaction tests after these transformations; its SHA-256 is recorded.

Architecture comparisons are kept separate:
- x86-64 ELF64 remains the verified baseline.
- i386 ELF32 is being explored with an `int 0x80` syscall backend and a one-load ELF32 linker script.
- DOS COM flat binaries remain a candidate platform, but existing tiny DOS artifacts are only reduced-rule prototypes or move-generation components. They do not establish a full-rule Shogi size result.

A candidate is accepted only after the exact measured file passes the same interaction suite. Core rule changes must also pass the reference rule tests and the combined compact-layout CI job.

## Guinness World Records status

The proposed title and measurement contract remain provisional. The public Guinness record for the smallest chess computer program currently displays 354 bytes, achieved on 23 September 2022; that record is a comparison point, not proof that its measurement method matches this project's stripped ELF metric. Guinness must approve the title and issue the title-specific guidelines before any result is described as an official attempt. See [record-definition.md](record-definition.md) and [the 100-byte component experiment](100-byte-target.md).
