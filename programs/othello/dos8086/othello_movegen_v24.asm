bits 16
cpu 8086
org 0x100

; Othello DOS COM v24: sentinel-terminated direction table.
; 10x10 mailbox at DS:1000h; ES=DS, DF=0.
; Tags: empty=1, own=0, opponent=80h, border=2.
; Returns DI: one byte past a legal move; 1064h means NO_MOVE.

board equ 0x1000

start:
    mov al,1
    mov cx,100
    mov di,board
.scan:
    repne scasb
    jnz .done
    mov si,directions
.ray_dir:
    lodsb
    cmp al,1
    je .scan
    cbw
    xchg ax,bx
    lea bp,[di+bx]
    mov al,[di+bx]
    inc bx
    test al,al
    jns .advance
.walk:
    add bp,bx
    mov al,[bp]
    test al,al
    js .walk
    jz .done
.advance:
    jmp .ray_dir
.done:
    ret

directions:
    db -12,-11,-10,-2,0,8,9,10,1
