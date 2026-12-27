; Shared 0x88 leaper generator for knights and kings.
; Entry: HL=vector-list address, B=source square, IXH=side colour bit
; (0 or 2), DE=destination output pointer. Board page is $7F00.
; Every vector is a one-step move; vectors end with zero.
; Returns the ordered empty/enemy destinations; DE points to list end.
        org 30000
next_vector:
        ld a,(hl)
        inc hl
        or a
        ret z
        add a,b
        ld c,a
        and $88
        jr nz,next_vector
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
        jr next_vector
knight_vectors:
        db $df,$e1,$ee,$f2,$0e,$12,$1f,$21,0
king_vectors:
        db $ef,$f0,$f1,$ff,$01,$0f,$10,$11,0
