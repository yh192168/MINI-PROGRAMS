; Independent shared 0x88 sliding-ray generator prototype.
; Entry: HL=vector-list address, B=source square (0x00..0x77),
; IXH=side colour bit (0 or 2), DE=destination-byte output buffer.
; Board page: $7F00. Vector list: signed deltas terminated by zero.
; Empty squares are emitted and the ray continues; an enemy is emitted
; then blocks; a friendly piece blocks without being emitted.
; DE returns just past the ordered destination list.
; No check/king-safety validation or full engine/search is included.
        org 30000
next_vector:
        ld a,(hl)
        inc hl
        or a
        ret z
        db $dd,$6f
        ld c,b
ray_step:
        ld a,c
        db $dd,$85
        ld c,a
        and $88
        jr nz,next_vector
        push hl
        ld h,$7f
        ld l,c
        ld a,(hl)
        or a
        jr z,store_dest
        and 2
        db $dd,$bc
        jr z,blocked
store_dest:
        ld a,c
        ld (de),a
        inc de
        pop hl
        jr z,ray_step
        jr next_vector
blocked:
        pop hl
        jr next_vector
rook_vectors:
        db $01,$ff,$10,$f0,0
bishop_vectors:
        db $0f,$f1,$11,$ef,0
queen_vectors:
        db $01,$ff,$10,$f0,$0f,$f1,$11,$ef,0
