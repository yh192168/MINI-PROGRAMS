; 71-byte ASCII board + coordinate input + byte-move loop.
; Board rows are 9 bytes: 8 squares followed by CR.
; Coordinate index = rank*9 + file. C=CFh is retained by ROM RST 16.
; Empty squares are '.', and the preloaded board includes row CR bytes.
        org 30000
start:
        call display_board
        ld hl,23560
        call getkey
        sub 'a'
        ld d,a
        call getkey
        add a,c
        ld b,a
        rlca
        rlca
        rlca
        add a,b
        add a,d
        ld d,a
        call getkey
        sub 'a'
        ld e,a
        call getkey
        add a,c
        ld b,a
        rlca
        rlca
        rlca
        add a,b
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
        ld bc,$48CF
display_square:
        ld a,(hl)
        rst 16
        inc hl
        djnz display_square
        ret
getkey:
        ld (hl),0
waitkey:
        ld a,(hl)
        or a
        jr z,waitkey
        ret
