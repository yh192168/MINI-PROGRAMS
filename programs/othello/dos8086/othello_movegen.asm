bits 16
cpu 8086
org 0x100

; DOS COM Othello move selector.
; Caller RAM input: 10x10 mailbox at DS:1000h.
; Border bytes must be 0Fh; playable cells are 0=empty, 1=side, 2=opponent.
; Output byte at DS:1200h: 0..63=lowest legal square, 64=PASS, 65=END.

board equ 0x1000
result equ 0x1200

start:
    cld
    mov al,1
    call find
    cmp al,0xff
    jne .save
    mov al,2
    call find
    cmp al,0xff
    mov al,65
    je .save
    mov al,64
.save:
    mov [result],al
    int 0x20

; AL = side code (1 or 2). Returns AL = first legal square or FFh.
find:
    mov [side],al
    mov ah,3
    sub ah,al
    mov [enemy],ah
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
    cmp al,[enemy]
    jne .ray_dir
.walk:
    add bx,dx
    mov al,[bx]
    cmp al,[enemy]
    je .walk
    cmp al,[side]
    je .found
    jmp .ray_dir
.found:
    mov ax,di
    ret
.next:
    inc bp
    inc di
    test di,7
    jnz .column
    add bp,2
.column:
    loop .square
    mov al,0xff
    ret

side db 0
enemy db 0
directions:
    db -11,-10,-9,-1,1,9,10,11,0
