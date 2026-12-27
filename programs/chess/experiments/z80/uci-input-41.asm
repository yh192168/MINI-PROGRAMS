; 41-byte coordinate parser variant.
; Input four lowercase UCI chars through ZX Spectrum LAST_K.
; Output D=source index, E=target index (a1=0..h8=63).
        org 30000
getmove:
        ld hl,23560
        call getkey
        sub 'a'
        ld d,a
        call getkey
        dec a
        rlca
        rlca
        rlca
        add a,d
        ld d,a
        call getkey
        sub 'a'
        ld e,a
        call getkey
        dec a
        rlca
        rlca
        rlca
        add a,e
        ld e,a
        ret
getkey:
        ld (hl),0
waitkey:
        ld a,(hl)
        or a
        jr z,waitkey
        ret
