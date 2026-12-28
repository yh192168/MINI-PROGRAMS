bits 16
org 0x100

; Read one character without echo, echo it through DOS, then return.
; COM entry runs with the PSP termination address on the initial stack.
start:
    mov ah, 0x08
    int 0x21
    mov dl, al
    mov ah, 0x02
    int 0x21
    ret
