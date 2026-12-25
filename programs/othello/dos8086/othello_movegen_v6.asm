bits 16
cpu 8086
org 0x100

; Othello DOS COM v6: mailbox-index result profile.
; 10x10 mailbox at DS:1000h; border=0Fh, empty=0, own=1, opponent=2.
; DS:1200h = 0 for NO_MOVE; otherwise 11..88 is the row-major mailbox cell offset.
; DS=SS; RET returns via the DOS PSP INT 20h stub.

board equ 0x1000
result equ 0x1200

start:
    cld
    mov byte [result],0
    mov bx,board+11
    mov cx,0x0808
.row:
.col:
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
    dec cl
    jnz .col
    add bx,2
    mov cl,8
    dec ch
    jnz .row
    ret

directions:
    db -11,-10,-9,-1,1,9,10,11,0
