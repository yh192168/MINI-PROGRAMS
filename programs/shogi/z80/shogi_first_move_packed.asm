; Z80 packed-board full-board first-candidate selector.
; Raw subroutine image at 8000h. The first 10 bytes are direction vectors;
; call first_move at 800Ah.
; Caller supplies a compact 256-byte board page at 2000h:
;   00h = empty or White-occupied
;   13h = Pawn/Lance       (count 1, vector offset 3)
;   28h = Knight           (count 2, vector offset 8)
;   53h = Silver           (count 5, vector offset 3)
;   60h = Gold/promoted minor (count 6, vector offset 0)
;   44h = Bishop           (count 4, vector offset 4)
;   40h = Rook             (count 4, vector offset 0)
;   80h = King/Horse/Dragon (count 8, vector offset 0)
;   FFh = mailbox sentinel and page padding
; On success: DE=source, HL=target, CF=0.
; No candidate: CF=1.
; All moves are one-step candidates; sliding rays are not traced.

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

        push hl
        ld c,a
        and 0x0f
        ld e,a
        ld a,c
        rrca
        rrca
        rrca
        rrca
        and 0x0f
        ld b,a
        pop hl
        ld c,l
        push hl
        call selector
        jr z,scan_found
        pop hl
scan_next:
        inc l
        jr nz,scan_loop
        scf
        ret
scan_found:
        pop de
        ret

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
