; Z80 compact-metadata full-board selector, B-register status ABI.
; Raw image at 8000h; call first_move at 800Ah.
; Caller supplies a 256-byte page at 2000h:
;   00h = empty or White-occupied
;   7Fh = ordinary sentinel/padding
;   81h = special final dummy sentinel at offset FFh
; Black piece byte: bit7=1, bits4..6=vector offset, bits0..3=count.
;   D1h Pawn/Lance, 82h Knight, D5h Silver
;   A6h Gold/promoted minor, E4h Bishop, A4h Rook, A8h King/Horse/Dragon
; Found: B>0, C=source low byte, HL=target.
; No move: B=0. One-step pseudo-legal candidates only.

        org 0x8000
vectors:
        db 0xeb,0xed,0xff,0x01,0x0a,0xf6,0xf5,0xf7,0x09,0x0b

first_move:
        ld d,0x80
        ld hl,0x2000
scan_loop:
        ld a,(hl)
        ld e,a
        add a,a
        jr nc,scan_next
        ld c,l
        ld a,e
        and 0x0f
        ld b,a
        ld a,e
        rrca
        rrca
        rrca
        rrca
        and 0x07
        ld e,a
selector:
        ld a,(de)
        inc de
        add a,c
        ld l,a
        ld a,(hl)
        or a
        ret z
        djnz selector
        ld l,c
scan_next:
        inc l
        jr nz,scan_loop
        ret
