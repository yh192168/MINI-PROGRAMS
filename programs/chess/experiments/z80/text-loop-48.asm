; 48-byte ZX Spectrum ASCII board editor with explicit keyboard mode setup.
; Forces L mode and clears Caps Lock so LAST_K returns expected ASCII keys.
; Board: 72 bytes at $9000; each rank has 8 ASCII pieces + CR.
; Square symbol = ASCII 33 + (rank*9 + file); input is source then destination.
; Three characters [, \, ] require entering Extended mode first (both shifts).
; Requires standard ZX Spectrum ROM IY base at $5C3A and IM1 interrupts.
        org 30000
start:
        res 3,(iy+1)          ; clear K-mode bit in FLAGS
        res 3,(iy+$30)        ; force Caps Lock off in FLAGS2
        ld hl,23560
        ld de,$9000
        ld bc,$48DF
display_square:
        ld a,(de)
        rst 16
        inc de
        djnz display_square
        call getkey
        add a,c
        ld d,a
        call getkey
        add a,c
        ld e,a
apply_move:
        ld h,$90
        ld l,d
        ld a,(hl)
        ld (hl),'.'
        ld l,e
        ld (hl),a
        jr start
getkey:
        xor a
        ld (hl),a
waitkey:
        or (hl)
        jr z,waitkey
        ret
