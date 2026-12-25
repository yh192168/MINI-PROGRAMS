bits 16
cpu 8086
org 0x100

; DOS COM Othello selector v2: carry-flag returns and paired state store.
; DS=SS points to the COM segment. Board contract is in README.md.
board equ 0x1000
result equ 0x1200

start:
    cld
    mov al,1
    call find
    jnc .save
    mov al,2
    call find
    mov al,65
    jc .save
    mov al,64
.save:
    mov [result],al
    int 0x20

; AL=side (1 or 2). CF=0 and AL=move; CF=1 if no move.
find:
    mov ah,3
    sub ah,al
    mov [side],ax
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
    xchg ax,dx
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
    clc
    ret
.next:
    inc bp
    inc di
    test di,7
    jnz .column
    add bp,2
.column:
    loop .square
    stc
    ret

side db 0
enemy db 0
directions:
    db -11,-10,-9,-1,1,9,10,11,0
