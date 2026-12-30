; Z80 full-board first-candidate selector.
; Raw subroutine image at 8000h. Caller supplies a compact 256-byte board page:
;   00h = empty or White-occupied
;   01..07 = Black move classes (P/L, N, S, G/promoted minor, B, R, K/Horse/Dragon)
;   FFh = mailbox sentinel and page padding
; Board is at 2000h. The routine scans all 256 bytes, including sentinel padding.
; On success: DE=source, HL=target, CF=0.
; No candidate: CF=1.
; All moves are one-step candidates; sliding rays are not traced.

        org 0x8000

first_move:
        ld hl,0x2000
scan_loop:
        ld a,(hl)
        or a
        jr z,scan_next
        cp 0xff
        jr z,scan_next

        push hl
        dec a
        add a,a
        ld e,a
        ld d,0
        ld hl,piece_table
        add hl,de
        ld e,(hl)
        inc hl
        ld b,(hl)
        ld hl,vectors
        add hl,de
        ex de,hl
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

vectors:
        db 0xff,0x01,0x0a,0xf6,0xf5,0xf7,0x09,0x0b
        db 0xeb,0xed

; [offset,count] into the shared 10-byte direction data.
piece_table:
        db 3,1    ; Pawn / Lance
        db 8,2    ; Knight
        db 3,5    ; Silver
        db 0,6    ; Gold / promoted Pawn, Lance, Knight, Silver
        db 4,4    ; Bishop
        db 0,4    ; Rook
        db 0,8    ; King / Horse / Dragon
