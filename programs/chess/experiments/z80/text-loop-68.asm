; 68-byte terminal board editor using 9-byte rows (8 squares + CR).
; ZX Spectrum 48K: RST 16 prints A; LAST_K at 23560 supplies keys.
; Board: 72 ASCII bytes at $9000; every ninth byte is carriage return.
; This is a byte-move editor only: no legality, turns, or computer reply.
        org 30000
start:
display_board:
        ld hl,$9000
        ld b,72
display_square:
        ld a,(hl)
        rst 16
        inc hl
        djnz display_square
        ld hl,23560
        call getkey
        sub 'a'
        ld d,a
        call getkey
        sub '1'
        ld c,a
        rlca
        rlca
        rlca
        add a,c
        add a,d
        ld d,a
        call getkey
        sub 'a'
        ld e,a
        call getkey
        sub '1'
        ld c,a
        rlca
        rlca
        rlca
        add a,c
        add a,e
        ld e,a
apply_move:
        ld hl,$9000
        ld l,d
        ld a,(hl)
        ld (hl),'.'
        ld l,e
        ld (hl),a
        jp start
getkey:
        ld (hl),0
waitkey:
        ld a,(hl)
        or a
        jr z,waitkey
        ret
