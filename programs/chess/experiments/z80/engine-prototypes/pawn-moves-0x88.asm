; Independent 0x88 pawn-move generator prototype.
; White entry at offset 0; black entry at offset 5.
; Entry contract: B=source square, IXH=side bit (white 0 / black 2),
; DE=output buffer. Board page is $7F00. Output is ordered square indices.
; Generates one-step forward if empty and diagonal captures if enemy.
; Omits double pushes, promotion, en-passant, check and king-safety tests.
        org 30000
white_entry:
        db $dd,$2e,$10
        jr pawn_common
black_entry:
        db $dd,$2e,$f0
pawn_common:
        ld a,b
        db $dd,$85
        ld c,a
        and $88
        jr nz,diag_left
        ld h,$7f
        ld l,c
        ld a,(hl)
        or a
        jr nz,diag_left
        ld a,c
        ld (de),a
        inc de
diag_left:
        ld a,b
        db $dd,$85
        dec a
        ld c,a
        and $88
        jr nz,diag_right
        ld h,$7f
        ld l,c
        ld a,(hl)
        or a
        jr z,diag_right
        and 2
        db $dd,$bc
        jr z,diag_right
        ld a,c
        ld (de),a
        inc de
diag_right:
        ld a,b
        db $dd,$85
        inc a
        ld c,a
        and $88
        jr nz,pawn_done
        ld h,$7f
        ld l,c
        ld a,(hl)
        or a
        jr z,pawn_done
        and 2
        db $dd,$bc
        jr z,pawn_done
        ld a,c
        ld (de),a
        inc de
pawn_done:
        ret
