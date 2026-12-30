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
