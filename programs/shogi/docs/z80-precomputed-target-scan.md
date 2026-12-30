# Z80 precomputed-target scan experiment

Date: 2026-12-30  
Status: **verified 9-byte Z80 helper; CI run 52687703490 passed 71 oracle cases**

## Purpose

Test whether a narrower caller ABI can reduce the selected-source Z80 helper below the verified 20-byte direction-list selector.

The 20-byte helper reads signed direction deltas, adds the source low byte, and checks the resulting board square. This candidate instead receives a list of already-computed target low bytes. It therefore removes the one-byte `ADD A,C` instruction and does not embed the 10-byte direction table.

## Candidate

Source: [`z80/shogi_precomputed_target_scan.asm`](../z80/shogi_precomputed_target_scan.asm)

Expected raw instruction sequence:

| Instruction | Z80 encoding | Bytes |
|---|---|---:|
| `LD A,(DE)` | `1A` | 1 |
| `INC DE` | `13` | 1 |
| `LD L,A` | `6F` | 1 |
| `LD A,(HL)` | `7E` | 1 |
| `OR A` | `B7` | 1 |
| `RET Z` | `C8` | 1 |
| `DJNZ selector` | `10 F8` | 2 |
| `RET` | `C9` | 1 |
| **Expected total** | | **9** |

The expected byte count is confirmed by the assembled raw image. The exact binary is 9 bytes with SHA-256 `38f88f800278a0b301a692f29ffd0d1d511d73daa9f6fb80fdd0facc9ba8f236`.

## ABI

- CPU: base Z80 instruction set.
- H: high byte of the board memory page.
- DE: pointer to caller-provided candidate target low-byte list.
- B: candidate count, 1..255.
- Board: `00h` means available (empty or capturable White); nonzero means blocked.
- Return on success: Z=1 and HL points to the first available target.
- Return when all candidates are blocked: Z=0 and B=0.
- The caller must handle an empty candidate list before entering the routine.

Every target must be in the same 256-byte page as the board because the helper changes L but preserves H.

## Why it is smaller, and what moved outside

The verified 20-byte direction-list selector contains 10 bytes of code plus 10 bytes of reusable direction data. It performs the source-relative address addition internally.

This candidate contains 9 bytes of code and no direction data. It removes the source-relative addition because the caller supplies absolute low-byte target addresses. That is a narrower contract: the caller must already have generated the candidate list, including piece geometry, edge handling, and slider-ray stopping. The helper only scans that list for the first available square.

Consequently, **9 bytes must not be compared directly with 20 bytes as if both performed the same work**. The relevant total is 9 bytes plus the candidate-list storage and the caller-side code/data needed to construct it. For one-step pieces with short lists, the representation may be useful when the caller already has target addresses. For sliding pieces, a long expanded list can erase the saving.

## Verification

The test harness uses the existing independent Python Shogi move oracle and the Z80 emulator. It constructs geometric candidate lists, executes the assembled helper, and checks that any returned square is an oracle-approved pseudo-legal destination. It includes the standard-start pawn/lance cases, each unpromoted piece class, an all-targets-blocked case, and 60 deterministic randomized positions.

Command:

```sh
python -m pip install "z80==1.2.0"
python programs/shogi/tests/z80_precomputed_target_scan_test.py programs/shogi/z80/shogi_precomputed_target_scan.asm
```

The candidate was assembled and tested successfully in [GitHub Actions run 52687703490](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52687703490). The test reported 9 bytes, the SHA-256 above, and 71 oracle cases passed. It is now a verified 9-byte *helper* under the narrow caller-precomputed-target ABI; it is not a complete Shogi move generator or playable game.

## Decision rule

Keep this ABI only if the measured combined cost (helper + candidate-list data + caller-side target-list generation attributable to this call) beats the 20-byte reusable direction-list helper for a clearly stated workload. It is not a playable Shogi program and does not implement full Shogi rules.


### Exact opcode assertion added

The Z80 test now checks both the nine-byte length and the exact expected byte sequence:

```text
1A 13 6F 7E B7 C8 10 F8 C9
```

This catches an assembler-output mismatch that a size-only assertion would miss. It still does not count as an executed CI result until the `z80==1.2.0` test job runs.
