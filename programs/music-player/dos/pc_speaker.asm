bits 16
cpu 8086
org 100h

start:
    mov si, score
.next:
    lodsw
    test ax, ax
    jz .exit
    mov bx, ax
    lodsw
    push ax
    mov al, 0B6h
    out 43h, al
    mov ax, bx
    out 42h, al
    mov al, ah
    out 42h, al
    in al, 61h
    or al, 3
    out 61h, al
    pop ax
    mov cx, 1000
    mul cx
    mov cx, dx
    mov dx, ax
    mov ah, 86h
    int 15h
    in al, 61h
    and al, 0FCh
    out 61h, al
    jmp .next

.exit:
    mov ax, 4C00h
    int 21h

; PIT divisor, duration in milliseconds. Zero divisor terminates.
score:
    dw 2711, 200
    dw 1810, 200
    dw 2281, 400
    dw 0
