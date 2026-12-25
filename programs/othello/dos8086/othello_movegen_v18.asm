bits 16
cpu 8086
org 0x100

; Othello COM payload v18.
; Caller preloads BX=1000h, CX=100, DF=0; DS=SS.
; Mailbox tags: empty=1, own=0, opponent=80h, border=2.
; Writes BL (11..88 or 100) to DS:1200h and RETs to caller.

result equ 0x1200

start:
.square:
    cmp byte [bx],1
    jne .next
    mov si,directions
    mov dh,8
.ray_dir:
    lodsb
    cbw
    xchg ax,di
    lea bp,[bx+di]
    mov al,[bx+di]
    test al,al
    jns .advance
.walk:
    add bp,di
    mov al,[bp]
    test al,al
    js .walk
    jz .done
.advance:
    dec dh
    jnz .ray_dir
.next:
    inc bx
    loop .square
.done:
    mov [result],bl
    ret

directions:
    db -11,-10,-9,-1,1,9,10,11
