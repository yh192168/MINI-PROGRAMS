bits 16
cpu 8086
org 0x100

; Othello DOS COM v8: linear mailbox scan, mailbox-offset result.
; 10x10 mailbox at DS:1000h: border=0Fh, empty=0, own=1, opponent=2.
; DS:1200h = 11..88 for a move; 100 = NO_MOVE (outside the board).
; DS=SS; RET returns via the DOS PSP INT 20h stub.

board equ 0x1000
result equ 0x1200

start:
    cld
    mov bx,board
    mov cx,100
.square:
    cmp byte [bx],0
    jne .next
    mov si,directions
.ray_dir:
    lodsb
    or al,al
    jz .next
    cbw
    xchg ax,di
    mov bp,bx
    add bp,di
    mov al,[bp]
    cmp al,2
    jne .ray_dir
.walk:
    add bp,di
    mov al,[bp]
    cmp al,2
    je .walk
    cmp al,1
    je .found
    jmp .ray_dir
.found:
    mov [result],bl
    ret
.next:
    inc bx
    loop .square
    mov [result],bl
    ret

directions:
    db -11,-10,-9,-1,1,9,10,11,0
