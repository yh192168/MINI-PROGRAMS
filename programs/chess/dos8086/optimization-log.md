# DOS 8086 Chess optimization log

## 2026-12-27 — Platform decision

- Decision: shift the primary minimum-size target from Linux x86-64 ELF to 16-bit DOS COM / 8086 assembly.
- Rationale: a COM is a flat binary loaded at 0100h; it avoids ELF headers, C runtime startup, dynamic loading, and linker metadata.
- Toolchain direction: NASM -f bin, direct DOS interrupt I/O, no GUI, no C runtime.
- Existing Linux terminal game: retained as a correctness/reference baseline, not the primary minimum-size target.
- Prior-art references reviewed: Super Micro Chess (455 B simplified; 583 B full-FIDE profile) and Toledo Atomchess (352 B restricted COM; 779 B reloaded full-movement profile).
- No DOS Chess candidate has been assembled or tested yet. No new byte count is claimed.
- Next engineering step: create a separate executable profile and an independent 8086 test harness before optimizing.
