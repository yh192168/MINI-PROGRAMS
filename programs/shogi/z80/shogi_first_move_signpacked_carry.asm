; Z80 carry-propagating sign-packed selector with direct RET Z.
; Raw image at 8000h; call first_move at 800Ah.
; RET Z returns directly on an available target; OR A guarantees carry clear.
; Caller supplies a 256-byte page at 2000h:
;   00h = empty or White-occupied
;   7Fh = sentinel and unused page padding (non-negative)
;   83h = Pawn/Lance, 98h = Knight, C3h = Silver
;   D0h = Gold/promoted minor, B4h = Bishop, B0h = Rook
;   F0h = King/Horse/Dragon
; Bit 7 marks a Black piece. Bits 4..6 encode count-1; bits 0..3 vector offset.
; Sentinel 7Fh is below 80h: CP 80h sets carry, JR C skips it.
; The final 7Fh page pad leaves carry set on the no-candidate return.
; Found: C=source low byte, HL=target, carry clear. No move: carry set.
; One-step pseudo-legal candidates only; no slider ray tracing.

        org 0x8000
vectors:
        db 0xff,0x01,0x0a,0xf6,0xf5,0xf7,0x09,0x0b
        db 0xeb,0xed

first_move:
        ld d,0x80
        ld hl,0x2000
scan_loop:
        ld a,(hl)
        cp 0x80
        jr c,scan_next
        ld c,l
        ld b,a
        and 0x0f
        ld e,a
        ld a,b
        rrca
        rrca
        rrca
        rrca
        and 0x07
        inc a
        ld b,a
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
