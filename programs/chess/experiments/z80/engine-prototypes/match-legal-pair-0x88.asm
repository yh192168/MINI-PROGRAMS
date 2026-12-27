; 22-byte source/target matcher for flat legal-move pairs.
; Entry: D=source, E=target, HL=[source,target,...,$FF].
; Returns Carry=1/Z=0 on exact match; Carry=0/Z=0 if absent.
; Empty list or end marker returns Carry=0/Z=0.
        org 31872
match_pair:
        ld a,(hl)
        cp $ff
        jr nz,compare_pair
        ld a,1
        or a
        ret
compare_pair:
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
