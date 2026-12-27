; 20-byte 0x88 board move apply/undo primitives.
; Board page: $7F00. Valid source in B; destination in C.
; APPLY: moves source byte to target, clears source, returns captured byte in A.
; UNDO: input A=captured byte, restores captured target and moves piece back.
        org 30000
apply_move:
        ld h,$7f
        ld l,c
        ld e,(hl)
        ld l,b
        ld a,(hl)
        ld (hl),0
        ld l,c
        ld (hl),a
        ld a,e
        ret
undo_move:
        ld h,$7f
        ld l,c
        ld e,(hl)
        ld (hl),a
        ld l,b
        ld (hl),e
        ret
