# CHIP-8 VM v0.1

- 4 KiB memory, program entry at 0x200, 16 8-bit V registers, 16-bit I register, 16-level call stack.
- Display: 64×32 monochrome pixels.
- Implemented opcodes: 00E0, 00EE, 1NNN, 2NNN, 3XKK, 4XKK, 5XY0, 6XKK, 7XKK, 8XY0–8XY7, 9XY0, ANNN, DXYN, FX07, FX15, FX18, FX1E.
- Sprite drawing clips at display edges and sets VF on pixel collision.
- Unknown opcodes halt with an error.
- Keyboard input, sound generation, random instructions, font ROM, and full SCHIP extensions are out of scope for v0.1.
