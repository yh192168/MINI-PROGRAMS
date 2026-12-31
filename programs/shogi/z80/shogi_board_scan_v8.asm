; Z80 whole-mailbox first-move selector v8, one-step movement only.
; Raw image origin: 8083h. Caller mailbox: 8001h..8082h (130 bytes).
; The board and image share page 80h; code follows the mailbox immediately.
; Board bytes: 00h = empty or White-occupied; 01h..08h = Black piece kinds;
; FFh = sentinel / off-board.
; Scans in reverse mailbox order. Sliders are probed one adjacent square only.
; Output on success: C = source address low byte, HL = target address, Z=1.
; Output on failure: Z=0. Board and stack are caller-owned.
; Descriptor bytes are [direction-count, direction-vector-low-byte].
; H remains the board/program page and is reused as D for descriptor/vector reads.

        org 0x8083

descriptors:
        db 1,0xb7
        db 1,0xb7
        db 2,0xbc
        db 5,0xb7
        db 6,0xb4
        db 4,0xb8
        db 4,0xb4
        db 8,0xb4

entry:
        ld hl,0x8082
scan:
        ld a,(hl)
        dec a
        add a,a
        jr c,next

select_source:
        add a,0x83
        ld e,a
        ld d,h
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

        ld l,c
next:
        dec l
        jr nz,scan
        inc l
        ret

vectors_common:
        db 0xff,0x01,0x0a,0xf6,0xf5,0xf7,0x09,0x0b
vectors_knight:
        db 0xeb,0xed
