# Pong — minimum computer-game project

Status: deterministic reference kernel plus a verified **1,608-byte freestanding Linux x86-64 terminal game**.

The game keeps its full interaction contract: a 40×20 playing field, player and CPU paddles, ball movement, wall and paddle collisions, scoring, CPU movement, a first-to-five win condition, keyboard input, and terminal rendering.

The tiny terminal frontend uses direct Linux x86-64 syscalls for terminal mode changes (`ioctl`), input (`read`), output (`write`), timing (`nanosleep`), and exit. It does not link the C library or use a runtime package manager. Terminal control is provided by the Linux TTY driver; the PTY smoke test verifies keyboard input, exit, score rendering, and cursor restoration.

## Verified complete-ELF measurements

| Candidate | Bytes | Flags | SHA-256 |
|---|---:|---|---|
| **Optimized freestanding terminal game** | **1,608** | GCC 15.2.0, `-Oz -flto -fno-jump-tables -fno-inline-small-functions -fno-tree-switch-conversion` | `625250842918532bb50f9f295073dcf78527d1c18f672ad97d77734ee15aedde` |
| `-Oz` + no jump tables + no switch conversion | 1,616 | no small-function inlining restriction | `e84aeed96587a6d888516c4c30f480cbbdefaeb0b9564f5f40082b44a98123be` |
| `-Oz` + no jump tables + no small-function inlining | 1,632 | no switch-conversion restriction | `cfe717bf358fd211d222d181ce0d6a70cfa2548a63757067fd255df2587d2973` |
| `-Oz` + no jump tables | 1,640 | — | `0d56e9c035ea0a15514dda121e5e66aaf50da1ecd6b3dcd299bb6d0ef3be8ee1` |
| Original `-Os` build | 1,728 | project baseline | `6f684797446ebbc05153245a49765897b84bad04ce5f28cbb5130211113d0d3a` |
| Dynamic POSIX terminal game | 14,456 | glibc + POSIX terminal APIs | — |

The best measured option combination reduces the complete ELF by **120 bytes (about 6.94%)** from the original baseline without changing the game kernel or terminal protocol.

Verification: kernel tests passed; each of the five compiler variants passed the PTY integration test, including keyboard quit, score rendering, and terminal cursor restoration. All candidates had no undefined symbols. See GitHub Actions run [#51879733971](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/51879733971).

The readable POSIX frontend and deterministic kernel remain as comparison implementations. The executable is a Linux terminal game, not a platform-independent ROM or bare-metal image. The 1,608-byte value is a reproducible project candidate, not a Guinness record.
