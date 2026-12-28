; ZX Spectrum 48K ROM input + character output probe.
; Assumes execution from BASIC with the normal ROM system variables/stack.
    org 32768
start:
    call 0x10a8
    jr nc, start
    rst 0x10
    ret
