; Intel 8080 one-source vector-list selector.
; Uses documented 8080 instructions only.
; Caller ABI:
;   HL = source address; H is also the page of every target square.
;   C  = low byte of source address (preserved).
;   DE = selected vector-list pointer.
;   B  = number of vectors (1..8).
;   SP = valid stack; caller invokes with CALL.
; Board encoding: 00h = empty/White; nonzero = blocked; FFh = sentinel.
; Return: Z=1 and HL=target when found; B>0.
;          B=0 when all directions are exhausted.
; Direction data is included; source selection and board preparation are not.

        org 0100h
selector:
        ldax d
        inx d
        add c
        mov l,a
        mov a,m
        ora a
        rz
        dcr b
        jnz selector
        ret

vectors_common:
        db 0ffh,01h,0ah,0f6h,0f5h,0f7h,09h,0bh
vectors_knight:
        db 0ebh,0edh
