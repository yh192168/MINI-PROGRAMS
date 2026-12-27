; Read four UCI coordinate characters using ZX Spectrum LAST_K.
; Output: D = source square (0..63), E = target square (0..63).
; Input is lowercase a1..h8. No echo or validation.
        org 30000

getmove:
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
        ret

getkey:
        ld (hl),0
waitkey:
        ld a,(hl)
        or a
        jr z,waitkey
        ret
