# Z80 ROM I/O baseline

This is a **12-byte input/output probe**, not a chess program.

Target: Sinclair ZX Spectrum 48K, loaded at address 30000 and started with RANDOMIZE USR 30000.

It clears LAST_K (23560), waits for a non-zero keyboard character, prints it through the Spectrum ROM routine RST 16, and repeats. It measures the cost of a minimal ROM-assisted keyboard-to-text loop so that the eventual 100-byte target does not hide user input and output behind an unspecified host.

Expected machine-code bytes:

`21 08 5C 36 00 7E B7 28 FC D7 18 F7`

Expected file size: **12 bytes**.

The assembly source is built in CI with Debian z80asm. The ROM is an explicit runtime dependency and is not counted in the 12-byte payload. This probe cannot be described as a chess game or as a record candidate.
