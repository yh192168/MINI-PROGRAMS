bits 16
cpu 8086
org 0x100

; Othello DOS COM v4: normalized one-move/no-move selector.
; 10x10 mailbox at DS:1000h; cells: 0=empty, 1=own, 2=opponent.
; Result at DS:1200h: 0..63 = move, 64 = NO_MOVE.
; DOS COM returns through the PSP's INT 20h stub at offset 0000h.
board equ 0x1000
result equ 0x1200

start:
    cld
    mov byte [result],64
    mov bp,board+11
    xor di,di
    mov cx,0x0808
.row:
.col:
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
    mov [result],di
    ret
.next:
    inc bp
    inc di
    dec cl
    jnz .col
    add bp,2
    mov cl,8
    dec ch
    jnz .row
    ret

directions:
    db -11,-10,-9,-1,1,9,10,11,0
