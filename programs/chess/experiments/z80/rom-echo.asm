; ZX Spectrum 48K ROM keyboard/character echo probe.
; Not a chess candidate. Measures the bare keyboard-to-screen path.
; Load at 30000 and run with RANDOMIZE USR 30000.
        org 30000

start:
        ld hl,23560       ; LAST_K system variable
poll:
        ld (hl),0         ; clear previous key
wait:
        ld a,(hl)         ; wait for a key
        or a
        jr z,wait
        rst 16            ; ROM print-A routine
        jr poll
