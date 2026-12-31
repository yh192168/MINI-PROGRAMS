; Z80 whole-mailbox first-move selector, one-step movement only.
; Input board: 10x13 mailbox at 2001h..2082h, all within page 20h.
;   00h = empty or White-occupied; 01h..08h = Black piece kinds;
;   FFh = sentinel / off-board.
; The first Black source having an unoccupied adjacent candidate is selected.
; Sliding pieces are tested one adjacent square per ray; rays are not traced.
; Output on success: C = source address low byte, HL = target address, Z=1.
; Output on failure: Z=0. Board and stack are caller-owned.
; Image is raw Z80 code/data; the descriptor table occupies page 80h offsets 00h..0Fh.

        org 0x8000

; [vector-low-byte, candidate-count] for piece kinds PAWN..KING.
; Offsets are checked against the assembled vector labels by the test harness.
descriptors:
        db 0x46,1
        db 0x46,1
        db 0x4b,2
        db 0x46,5
        db 0x43,6
        db 0x47,4
        db 0x43,4
        db 0x43,8

entry:
        ld hl,0x2001
scan:
        ld a,(hl)
        or a
        jr z,next
        inc a
        jr z,next
        push hl
        call select_source
        pop de
        ret z
        ex de,hl
next:
        inc hl
        ld a,l
        cp 0x83
        jr nz,scan
        or 1
        ret

select_source:
        ld a,(hl)
        dec a
        add a,a
        ld e,a
        ld d,0x80
        ld a,(de)
        ld c,a
        inc e
        ld a,(de)
        ld b,a
        ld e,c
        ld c,l
        ld h,0x20
move_loop:
        ld a,(de)
        inc de
        add a,c
        ld l,a
        ld a,(hl)
        or a
        ret z
        djnz move_loop
        ret

vectors_common:
        db 0xff,0x01,0x0a,0xf6,0xf5,0xf7,0x09,0x0b
vectors_knight:
        db 0xeb,0xed
