; 75-byte ASCII board + coordinate input + byte-move loop.
; RST 16 preserves BC, so display preloads C=CFh for rank decoding.
; Empty squares are stored as '.'; no empty-square display test.
; ZX Spectrum 48K: LAST_K at 23560 supplies keys; RST 16 prints A.
; Board: 64 ASCII bytes at $9000, including '.' for empty squares.
        org 30000
start:
        call display_board
        ld hl,23560
        call getkey
        sub 'a'
        ld d,a
        call getkey
        add a,c
        rlca
        rlca
        rlca
        add a,d
        ld d,a
        call getkey
        sub 'a'
        ld e,a
        call getkey
        add a,c
        rlca
        rlca
        rlca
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
display_board:
        ld hl,$9000
        ld bc,$40CF
display_square:
        ld a,(hl)
        rst 16
        inc hl
        ld a,l
        and 7
        jr nz,no_newline
        ld a,13
        rst 16
no_newline:
        djnz display_square
        ret
getkey:
        ld (hl),0
waitkey:
        ld a,(hl)
        or a
        jr z,waitkey
        ret
