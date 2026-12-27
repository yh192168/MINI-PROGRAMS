; 0x88 pseudo-to-legal candidate filter using make/undo and king attacks.
; Entry: IXH=side bit (white 0 / black 2).
; Calls fixed modules: scanner $7530, make/undo $7A00/$7A0C,
; king locator $7A20, attacked-square detector $7918.
; Pseudo list buffer $A000 (guard byte $A800), legal output $B000.
; Returns [source,destination] pairs followed by $FF at (IY).
; Excludes castling, en-passant and promotion; assumes one king per side.
        org 31488
legal_filter:
        db $dd,$7c
        ld ($bffe),a
        ld de,$a000
        call $7530
        ld a,$ff
        ld (de),a
        ld hl,$a000
        ld iy,$b000
next_piece:
        ld a,(hl)
        cp $ff
        jr z,filter_done
        ld b,a
        inc hl
next_target:
        ld a,(hl)
        inc hl
        cp $88
        jr z,next_piece
        ld c,a
        push hl
        ld h,$7f
        ld l,c
        ld a,(hl)
        bit 6,a
        jr nz,skip_king_capture
        push bc
        call $7a00
        push af
        call $7a20
        cp $80
        jr z,reject_move
        ld ($bffd),a
        ld a,($bffe)
        xor 2
        db $dd,$67
        ld a,($bffd)
        call $7918
        ld ($bffc),a
        ld a,($bffe)
        db $dd,$67
        ld a,($bffc)
        or a
        jr nz,reject_move
        pop af
        pop bc
        call $7a0c
        pop hl
        ld a,b
        ld (iy+0),a
        inc iy
        ld a,c
        ld (iy+0),a
        inc iy
        jr next_target
reject_move:
        pop af
        pop bc
        call $7a0c
        pop hl
        jr next_target
skip_king_capture:
        pop hl
        jr next_target
filter_done:
        ld (iy+0),$ff
        ret
