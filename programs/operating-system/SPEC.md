# Minimal BIOS Monitor v0.1

- Image: 512-byte IBM PC-compatible BIOS boot sector.
- CPU: 16-bit x86 real mode.
- Load address: physical 0x7C00.
- Firmware: BIOS video teletype (INT 10h) and keyboard input (INT 16h).
- Commands: H displays help, C clears the screen, R reboots through BIOS bootstrap interrupt 19h; other keys are echoed.
- Boot signature: 55 AA at byte offsets 510–511.
- This is a minimal bootable command monitor, not a protected-mode kernel, multitasking OS, filesystem, or general-purpose operating system.
