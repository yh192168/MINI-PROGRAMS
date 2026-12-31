; Z80 whole-mailbox first-move selector v9, one-step movement only.
; Input board: 10x13 mailbox at 2001h..2082h, all within page 20h.
; Encoding:
;   00h,02h,...,0Eh = Black piece kinds Pawn..King (kind index * 2).
;   C0h..CFh = empty or White-occupied squares (bit 6 set).
;   80h = sentinel / off-board (bit 6 clear, bit 7 set).
; Scans in reverse mailbox order. Sliders are probed one adjacent square only.
; Output on success: C = source address low byte, HL = target address, C=0.
; Output on failure: C=1. Board and stack are caller-owned.
; Descriptor bytes are [direction-count, direction-vector-low-byte].

        org 0x8000

descriptors:
        db 1,0x31
        db 1,0x32
        db 2,0x36
        db 5,0x31
        db 6,0x2e
        db 4,0x32
        db 4,0x2e
        db 8,0x2e

entry:
        ld hl,0x2082
scan:
        ld a,(hl)
        add a,a
        jr c,next

select_source:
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
        bit 6,(hl)
        ret nz
        djnz move_loop

        ld l,c
next:
        dec l
        jr nz,scan
        scf
        ret

vectors_common:
        db 0xff,0x01,0x0a,0xf6,0xf5,0xf7,0x09,0x0b
vectors_knight:
        db 0xeb,0xed
