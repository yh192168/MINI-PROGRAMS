; Z80 inlined packed-board full-board first-candidate selector.
; Raw subroutine image at 8000h; call first_move at 800Ah.
; Caller supplies compact board page at 2000h:
;   00h = empty or White-occupied
;   13h = Pawn/Lance, 28h = Knight, 53h = Silver
;   60h = Gold/promoted minor, 44h = Bishop, 40h = Rook
;   80h = King/Horse/Dragon, FFh = sentinel/padding
; Piece byte high nibble = direction count; low nibble = vector offset.
; Found: C=source low byte, HL=target, carry clear. The source page is 20h.
; No move: carry set. C is preserved by the candidate-check loop.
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
        or a
        jr z,scan_next
        cp 0xff
        jr z,scan_next
        ld c,l
        ld b,a
        and 0x0f
        ld e,a
        ld a,b
        rrca
        rrca
        rrca
        rrca
        and 0x0f
        ld b,a
selector:
        ld a,(de)
        inc de
        add a,c
        ld l,a
        ld a,(hl)
        or a
        jr z,scan_found
        djnz selector
        ld l,c
scan_next:
        inc l
        jr nz,scan_loop
        scf
        ret
scan_found:
        ret
