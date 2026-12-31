; Z80 one-source vector-list selector.
; CPU: Z80 / strict base instruction set.
; Caller ABI:
;   H = source's 256-byte page, C = source low byte (minus 10 for Knight)
;   DE = piece-specific signed-offset list
;   B = number of offsets (must be 1..8)
;   HL = source address, DE points at list; board shares H page.
; Board bytes: 00h = empty or White-occupied; FFh = sentinel; Black pieces nonzero.
; The caller collapses empty and White squares to zero before entry.
; Return: Z set and HL=target when found; Z clear and B=0 when none.
; Direction lists and this routine are included in the binary.
; Caller-side source selection / register setup is excluded.
; Knight reuses common offsets -11/-9 with C pre-biased by -10.
; All moves are one-step; sliders are intentionally not ray-traced.

        org 0x8000

selector:
        ld a,(de)
        inc de
        add a,c
        ld l,a
        ld a,(hl)
        or a
        ret z
        djnz selector
        ret

vectors_common:
        db 0xff,0x01,0x0a,0xf6,0xf5,0xf7,0x09,0x0b
