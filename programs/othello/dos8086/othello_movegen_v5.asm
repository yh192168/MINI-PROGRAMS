bits 16
cpu 8086
org 0x100

; Othello DOS COM v5: signed-cell encoding and normalized single result.
; 10x10 mailbox at DS:1000h: empty/border=0, own=80h, opponent=1.
; Result at DS:1200h: 0..63 = move, 64 = NO_MOVE.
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
    test al,al
    jle .ray_dir
.walk:
    add bx,dx
    mov al,[bx]
    test al,al
    jz .ray_dir
    js .found
    jmp .walk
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
