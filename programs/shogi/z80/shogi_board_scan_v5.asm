; Z80 whole-mailbox first-move selector v5, one-step movement only.
; Input board: 10x13 mailbox at 2001h..2082h, all within page 20h.
;   00h = empty or White-occupied; 01h..08h = Black piece kinds;
;   FFh = sentinel / off-board.
; Scans in reverse mailbox order. Sliders are probed one adjacent square only.
; Output on success: C = source address low byte, HL = target address, Z=1.
; Output on failure: Z=0. Board and stack are caller-owned.
; Descriptor bytes are [direction-count, direction-vector-low-byte].
; On no candidate, C retains the source offset so the caller can restore L.

        org 0x8000

descriptors:
        db 1,0x3b
        db 1,0x3b
        db 2,0x40
        db 5,0x3b
        db 6,0x38
        db 4,0x3c
        db 4,0x38
        db 8,0x38

entry:
        ld hl,0x2082
scan:
        ld a,(hl)
        dec a
        add a,a
        jr c,next
        call select_source
        ret z
        ld l,c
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
        ld b,a
        inc e
        ld a,(de)
        ld e,a
        ld c,l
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
