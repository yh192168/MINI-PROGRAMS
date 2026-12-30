; Z80 one-source vector-list selector.
; CPU: Z80 / strict base instruction set.
; Caller ABI:
;   H = source's 256-byte page, C = source low byte
;   DE = piece-specific signed-offset list
;   B = number of offsets (must be 1..8)
;   HL = source address, DE points at list; board shares H page.
; Board bytes: 80h = empty or White-occupied; all other values blocked.
; Return: Z set and HL=target when found; Z clear and B=0 when none.
; Direction lists and this routine are included in the binary.
; Caller-side source selection / register setup is excluded.
; All moves are one-step; sliders are intentionally not ray-traced.

        org 0x8000

selector:
        ld a,(de)
        inc de
        add a,c
        ld l,a
        ld a,(hl)
        cp 0x80
        ret z
        djnz selector
        ret

vectors_pawn:
        db -10
vectors_knight:
        db -21,-19
vectors_silver:
        db -11,-10,-9,9,11
vectors_gold:
        db -11,-10,-9,-1,1,10
vectors_bishop:
        db -11,-9,9,11
vectors_rook:
        db -10,-1,1,10
vectors_king:
        db -11,-10,-9,-1,1,9,10,11
