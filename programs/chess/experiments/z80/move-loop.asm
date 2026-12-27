; Read a1h8-style coordinates, move a byte on the RAM board, repeat.
; ZX Spectrum 48K keyboard dependency: LAST_K at 23560.
; Board storage: 64 bytes at $9000. No display or chess-rule validation.
        org 30000
start:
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
