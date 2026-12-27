; Text-only board display + coordinate input + byte move loop.
; ZX Spectrum 48K: RST 16 prints A; LAST_K at 23560 supplies keys.
; Board: 64 ASCII bytes at $9000, zero means empty.
; Input: four lowercase coordinates such as e2e4.
; This is a move editor only; it does not validate chess rules.
        org 30000
start:
        call display_board

        ld hl,23560
        call getkey
        sub 'a'
        ld d,a
        call getkey
        sub '1'
        rlca
        rlca
        rlca
        add a,d
        ld d,a
        call getkey
        sub 'a'
        ld e,a
        call getkey
        sub '1'
        rlca
        rlca
        rlca
        add a,e
        ld e,a
        jp apply_move

getkey:
        ld (hl),0
waitkey:
        ld a,(hl)
        or a
        jr z,waitkey
        ret

apply_move:
        ld hl,$9000
        ld l,d
        ld a,(hl)
        ld (hl),0
        ld l,e
        ld (hl),a
        jp start

display_board:
        ld hl,$9000
        ld b,64
display_square:
        ld a,(hl)
        or a
        jr nz,display_char
        ld a,'.'
display_char:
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
