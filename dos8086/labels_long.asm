bits 16
org 0x100
start:
    mov al, 1
    call increment_value
    ret
increment_value:
    inc al
    ret
