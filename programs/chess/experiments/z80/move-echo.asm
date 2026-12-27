; Four-key move-input echo probe for ZX Spectrum 48K.
; Not a chess candidate: captures no coordinates and stores no game state.
        org 30000

start:
        ld hl,23560       ; LAST_K system variable
        ld b,4            ; source file, source rank, target file, target rank
readkey:
        ld (hl),0         ; clear previous key
waitkey:
        ld a,(hl)
        or a
        jr z,waitkey
        rst 16            ; echo key using ROM printer
        djnz readkey
        jr start
