; Independent 0x88 knight candidate generator prototype.
; Entry: B=source square (0x00..0x77), IXH=side colour bit (0 or 2),
; DE=destination-byte buffer. Board is a 0x88 page at $7F00.
; Outputs every empty/enemy destination in DE, then returns; DE=end pointer.
; IXH is used only as a colour input. No legality/check test or move search.
        org 30000
entry:
        ld hl,knight_vectors
next:
        ld a,(hl)
        inc hl
        or a
        ret z
        add a,b
        ld c,a
        and $88
        jr nz,next
        push hl
        ld h,$7f
        ld l,c
        ld a,(hl)
        or a
        jr z,emit
        and 2
        db $dd,$bc
        jr z,skip
emit:
        ld a,c
        ld (de),a
        inc de
skip:
        pop hl
        jr next
knight_vectors:
        db $df,$e1,$ee,$f2,$0e,$12,$1f,$21,0
