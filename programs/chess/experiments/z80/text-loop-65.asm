; 67-byte ASCII board + coordinate input + byte-move loop.
; Board stores 8 squares plus CR per rank (9-byte stride); empty='.'.
; HL=LAST_K and C=-'1' are initialized before display.
; Spectrum ROM RST 16 preserves BC, DE and HL, so DE streams the board
; while HL/C remain available for input and coordinate conversion.
        org 30000
start:
        ld hl,23560
        ld de,$9000
        ld bc,$48CF
display_square:
        ld a,(de)
        rst 16
        inc de
        djnz display_square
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
        jr start
getkey:
        ld (hl),0
waitkey:
        xor a
        ld (hl),a
        or (hl)
        jr z,waitkey
        ret
