# DOS 8086 Chess optimization log

## 2026-12-27 — Platform decision

- Primary minimum-size target changed from Linux x86-64 ELF to 16-bit DOS COM / 8086 assembly.
- Rationale: flat COM avoids ELF/MZ headers, C runtime startup, dynamic loading, and linker metadata.
- Toolchain: NASM -f bin; DOS character I/O for the eventual complete game.
- Existing Linux terminal game remains a reference profile.

## 2026-12-27 — Knight pseudo-legal component, size experiments

- v0: 44-byte prototype. It accepted the source square in SI, initialized the knight displacement table, enumerated eight offsets, filtered 0x88 boundaries and friendly-occupied squares, wrote destinations, and returned the count in CX. GNU as --32 / objcopy x86-16 probe measured 44 bytes. NASM measurement and emulator verification pending at the time.
- v1: 37 bytes. Removed the output counter in DX and the final CX copy. The caller can derive the number of emitted destinations from the output pointer difference.
- v2: 35-byte candidate. Changed the source-square input to caller-preloaded BP, eliminating the two-byte MOV BP,SI. The current NASM build script expects 35 bytes and compares default vs -Ox output.
- Current behavior is deliberately narrow: knight pseudo-legal destinations only, with a fixed 0x88 board at DS:1000h and relative occupancy values 0/1/2. It does not check king safety, pins, check, or source-piece identity.
- Current candidate is a callable code component, not a standalone COM game. The 100-byte target is therefore not yet achieved for a complete chess executable.
- Current test plan: all 64 valid source squares plus 1,000 deterministic random board cases against a separate oracle in Unicorn's 16-bit x86 mode. The latest GitHub Actions run is the authoritative pass/fail result.
