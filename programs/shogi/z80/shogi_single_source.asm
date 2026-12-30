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
        db 0xf6
vectors_knight:
        db 0xeb,0xed
vectors_silver:
        db 0xf5,0xf6,0xf7,0x09,0x0b
vectors_gold:
        db 0xf5,0xf6,0xf7,0xff,0x01,0x0a
vectors_bishop:
        db 0xf5,0xf7,0x09,0x0b
vectors_rook:
        db 0xf6,0xff,0x01,0x0a
vectors_king:
        db 0xf5,0xf6,0xf7,0xff,0x01,0x09,0x0a,0x0b
