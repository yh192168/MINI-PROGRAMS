bits 16
cpu 8086
org 0x100

; Othello DOS COM v13: BP scan pointer, BX ray pointer.
; 10x10 mailbox: empty=1, own=0, opponent=80h, border=2.
; DS:1200h receives a 16-bit offset: a legal mailbox cell, or 1064h
; (one past the 100-byte mailbox) when no move exists.
; DS=SS; RET returns through the DOS PSP INT 20h stub.

board equ 0x1000
result equ 0x1200

start:
    cld
    mov bp,board
    mov cx,100
.square:
    cmp byte [bp],1
    jne .next
    mov si,directions
    mov dh,8
.ray_dir:
    lodsb
    cbw
    xchg ax,di
    lea bx,[bp+di]
    mov al,[bx]
    test al,al
    jns .advance
.walk:
    add bx,di
    mov al,[bx]
    test al,al
    js .walk
    jz .done
.advance:
    dec dh
    jnz .ray_dir
.next:
    inc bp
    loop .square
.done:
    mov [result],bp
    ret

directions:
    db -11,-10,-9,-1,1,9,10,11
