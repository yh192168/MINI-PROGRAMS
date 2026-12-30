.module shogi_sm83
.globl _selector

.area _CODE
_selector:
    ld a,(de)
    inc de
    add a,c
    ld l,a
    ld a,(hl)
    or a
    ret z
    dec b
    jr nz,_selector
    ret

_vectors_common:
    .db 0xff,0x01,0x0a,0xf6,0xf5,0xf7,0x09,0x0b
_vectors_knight:
    .db 0xeb,0xed

.area _DATA
