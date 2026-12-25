bits 16
cpu 8086
org 0x100

; Othello DOS COM v3: normalized side, one-move/no-move selector.
; Input: 10x10 sentinel mailbox at DS:1000h; side=1, opponent=2.
; Output: DS:1200h = 0..63 first legal square, 64=no legal move.
board equ 0x1000
result equ 0x1200

start:
    cld
    mov bp,board+11
    xor di,di
    mov cx,64
.square:
    cmp byte [bp],0
    jne .next
    mov si,directions
.ray_dir:
    lodsb
    or al,al
    jz .next
    cbw
    mov dx,ax
    mov bx,bp
    add bx,dx
    mov al,[bx]
    cmp al,2
    jne .ray_dir
.walk:
    add bx,dx
    mov al,[bx]
    cmp al,2
    je .walk
    cmp al,1
    je .found
    jmp .ray_dir
.found:
    mov ax,di
    jmp .exit
.next:
    inc bp
    inc di
    test di,7
    jnz .column
    add bp,2
.column:
    loop .square
    mov al,64
.exit:
    mov [result],al
    int 0x20

directions:
    db -11,-10,-9,-1,1,9,10,11,0
