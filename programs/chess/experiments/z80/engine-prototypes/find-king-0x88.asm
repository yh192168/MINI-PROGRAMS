; 41-byte 0x88 king locator.
; Entry: IXH=side bit (white 0 / black 2); board page is $7F00.
; Returns A=the first king square of that side, or $80 if absent.
        org 30000
find_king:
        ld b,0
scan_square:
        ld a,b
        and $88
        jr nz,row_skip
        ld h,$7f
        ld l,b
        ld a,(hl)
        bit 6,a
        jr z,next_square
        and 2
        db $dd,$bc
        jr nz,next_square
        ld a,b
        ret
next_square:
        inc b
        bit 3,b
        jr nz,row_skip
        jr scan_square
row_skip:
        ld a,b
        and $f0
        add a,$10
        ld b,a
        bit 7,b
        ret nz
        jr scan_square
