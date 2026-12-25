bits 16
cpu 8086
org 0x100

; Othello DOS COM v16: fall-through direction scan and opponent-ray loop.
; 10x10 mailbox: empty=1, own=0, opponent=80h, border=2.
; DS:1200h = 11..88 for a move; 100 = NO_MOVE.

board equ 0x1000
result equ 0x1200

start:
    cld
    mov bx,board
    mov cx,100
.square:
    cmp byte [bx],1
    jne .next
    mov si,directions
.ray_dir:
    lodsb
    or al,al
    jz .next
    cbw
    xchg ax,di
    lea bp,[bx+di]
    mov al,[bx+di]
    test al,al
    js .walk
    jmp short .ray_dir
.walk:
    add bp,di
    mov al,[bp]
    test al,al
    js .walk
    jz .done
    jmp short .ray_dir
.next:
    inc bx
    loop .square
.done:
    mov [result],bl
    ret

directions:
    db -11,-10,-9,-1,1,9,10,11,0
