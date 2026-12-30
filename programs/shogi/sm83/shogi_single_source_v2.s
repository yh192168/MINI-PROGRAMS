; SM83-specific Shogi selected-source one-step selector.
; CPU: Sharp SM83 (Game Boy-compatible instruction set).
; Caller ABI:
;   HL = piece-specific direction-list pointer
;   C  = selected source square low byte
;   D  = high byte of the board page (E is overwritten)
;   B  = number of direction offsets (1..8)
; Board bytes: 00h = empty or White-occupied; nonzero = blocked.
; Return: B>0 and DE=target when an available target is found.
;         B=0 when every candidate is blocked.
; The selector checks one-step destinations only; sliders are not ray-traced.
; Direction data is included; source selection and board setup are caller work.

.module shogi_sm83_v2
.globl _selector_v2

.area _CODE
_selector_v2:
    ld a,(hl+)
    add a,c
    ld e,a
    ld a,(de)
    or a
    ret z
    dec b
    jr nz,_selector_v2
    ret

_vectors_common:
    .db 0xff,0x01,0x0a,0xf6,0xf5,0xf7,0x09,0x0b
_vectors_knight:
    .db 0xeb,0xed

.area _DATA
