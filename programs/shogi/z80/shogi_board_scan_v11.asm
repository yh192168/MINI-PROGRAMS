; Z80 whole-mailbox first-move selector v11, one-step movement only.
; Shared 256-byte page 80h layout:
;   program image: 8000h..8035h
;   leading sentinel guard: 807Dh
;   10x13 mailbox: 807Eh..80FFh (130 bytes)
; Caller ABI: H must already be 80h on entry; L is overwritten.
; The caller supplies the mailbox, H=80h, and a valid stack.
; Board encoding:
;   00h..07h = Black piece kinds Pawn..King (kind index).
;   C0h..CFh = empty or White-occupied squares (bit 6 set).
;   80h = sentinel / off-board (bit 6 clear, bit 7 set).
; Scans mailbox in increasing address order. Sliders are probed one adjacent
; square only. The guard at 807Dh protects the extreme -21 mailbox offset.
; Output on success: C = source address low byte, HL = target address, Z=0.
; Output on failure: Z=1.
; Descriptor bytes are [direction-count, direction-vector-low-byte].
; H is the shared page for board, descriptors, and direction vectors.

        org 0x8000

descriptors:
        db 1,0x2f
        db 1,0x2f
        db 2,0x34
        db 5,0x2f
        db 6,0x2c
        db 4,0x30
        db 4,0x2c
        db 8,0x2c

entry:
        ld l,0x7e
scan:
        ld a,(hl)
        add a,a
        jr c,next

select_source:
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
        bit 6,(hl)
        ret nz
        djnz move_loop

        ld l,c
next:
        inc l
        jr nz,scan
        ret

vectors_common:
        db 0xff,0x01,0x0a,0xf6,0xf5,0xf7,0x09,0x0b
vectors_knight:
        db 0xeb,0xed
