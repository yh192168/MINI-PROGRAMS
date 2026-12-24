bits 16
org 0x100
s:
    mov al, 1
    call x
    ret
x:
    inc al
    ret
