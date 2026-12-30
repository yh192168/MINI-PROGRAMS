.setcpu "6502"

vector_ptr = $00
source_low = $02
board_page = $2000

.segment "CODE"
selector:
    lda (vector_ptr),y
    clc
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
vectors_knight:
    .byte $eb,$ed
