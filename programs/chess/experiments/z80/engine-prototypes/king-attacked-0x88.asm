; 45-byte king-square attack detector built on the 0x88 board dispatcher.
; Entry: A=target square (0x00..0x77), IXH=attacking side bit (0/2).
; Calls scanner at $7530, which calls pawn/slider/leaper modules.
; Returns A=1 if target occurs as a generated destination, else A=0.
; Uses move-list buffer $9A00 and scratch byte $BFFF.
; This detects pseudo-legal attacks, not pins or legal king safety.
        org 31000
entry:
        ld ($bfff),a
        ld de,$9a00
        call $7530
        ld b,d
        ld c,e
        ld hl,$9a00
        ld a,($bfff)
        db $dd,$6f
group:
        ld a,h
        cp b
        jr nz,group_data
        ld a,l
        cp c
        jr z,not_attacked
group_data:
        inc hl
next_target:
        ld a,(hl)
        inc hl
        db $dd,$bd
        jr z,attacked
        cp $88
        jr nz,next_target
        jr group
attacked:
        ld a,1
        ret
not_attacked:
        xor a
        ret
