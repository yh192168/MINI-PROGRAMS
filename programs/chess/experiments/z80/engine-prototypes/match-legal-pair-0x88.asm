; 17-byte source/target matcher for flat legal-move pairs.
; Entry: D=source, E=target, HL=[source,target,...,$FF].
; Returns Carry=1 on exact pair match; Carry=0 if absent.
        org 31872
match_pair:
        ld a,(hl)
        cp $ff
        ret z
        cp d
        inc hl
        jr nz,skip_pair
        ld a,(hl)
        cp e
        jr nz,skip_pair
        scf
        ret
skip_pair:
        inc hl
        jr match_pair
