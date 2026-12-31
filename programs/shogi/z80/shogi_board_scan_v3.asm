; Z80 whole-mailbox first-move selector v3, one-step movement only.
; Input board: 10x13 mailbox at 2001h..2082h, all within page 20h.
;   00h = empty or White-occupied; 01h..08h = Black piece kinds;
;   FFh = sentinel / off-board.
; The first Black source in reverse mailbox order having a legal adjacent
; candidate is selected. Sliders are probed one adjacent square per ray only.
; Output on success: C = source address low byte, HL = target address, Z=1.
; Output on failure: Z=0. Board and stack are caller-owned.
; Descriptors are relative to the assembled vector labels.

        org 0x8000

descriptors:
        db vectors_common+3,1
        db vectors_common+3,1
        db vectors_knight,2
        db vectors_common+3,5
        db vectors_common,6
        db vectors_common+4,4
        db vectors_common,4
        db vectors_common,8

entry:
        ld hl,0x2082
scan:
        ld a,(hl)
        dec a
        add a,a
        jr c,next
        push hl
        call select_source
        pop de
        ret z
        ex de,hl
next:
        dec l
        jr nz,scan
        inc l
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
