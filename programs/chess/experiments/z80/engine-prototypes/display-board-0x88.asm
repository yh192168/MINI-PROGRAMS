; 81-byte 0x88 ASCII board renderer.
; Reads the 8x8 valid squares from board page $7F00.
; Uses RST 16 for output; empty squares are '.', ranks end in CR.
; Piece bytes map through a compact 12-character table.
        org 32128
display_board:
        ld de,$7f70
        ld b,8
row:
        ld c,8
square:
        ld a,(de)
        or a
        jr z,empty
        push bc
        push de
        ld l,a
        and $70
        rrca
        rrca
        rrca
        rrca
        ld c,a
        ld a,l
        bit 3,a
        jr z,no_radius
        inc c
no_radius:
        bit 6,a
        jr z,no_king
        inc c
no_king:
        ld a,l
        and 2
        jr z,white
        ld a,c
        add a,6
        ld c,a
white:
        ld hl,chars
        ld a,c
        add a,l
        ld l,a
        ld a,(hl)
        pop de
        pop bc
        jr print
empty:
        ld a,'.'
print:
        rst 16
        inc e
        dec c
        jr nz,square
        ld a,13
        rst 16
        ld a,e
        sub $18
        ld e,a
        djnz row
        ret
chars:
        db 'P','N','B','R','Q','K','p','n','b','r','q','k'
