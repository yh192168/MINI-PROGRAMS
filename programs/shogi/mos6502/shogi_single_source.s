.setcpu "6502"

vector_ptr = $00
source_low = $02
board_page = $2000
; source_low is the source address relative to $2000, not $2001.
; Carry must be clear on entry; the caller owns this one-bit precondition.

.segment "CODE"
selector:
    lda (vector_ptr),y
    adc source_low
    tax
    lda board_page,x
    beq found
    dey
    bpl selector
    sec
    rts
found:
    clc
    rts

vectors_common:
    .byte $ff,$01,$0a,$f6,$f5,$f7,$09,$0b
