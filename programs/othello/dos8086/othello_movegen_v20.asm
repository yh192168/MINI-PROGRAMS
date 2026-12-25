bits 16
cpu 8086
org 0x100

; Othello DOS COM payload v20.
; Caller preloads BX=1000h, CX=100, SI=address of directions, DF=0.
; DS=SS; mailbox tags: empty=1, own=0, opponent=80h, border=2.
; Returns BL: 11..88 = mailbox cell; 100 = NO_MOVE.

start:
.square:
    cmp byte [bx],1
    jne .next
    push si
    mov dh,8
.ray_dir:
    lodsb
    cbw
    xchg ax,di
    lea bp,[bx+di]
    mov al,[bx+di]
    test al,al
    jns .advance
.walk:
    add bp,di
    mov al,[bp]
    test al,al
    js .walk
    jz .found
.advance:
    dec dh
    jnz .ray_dir
    pop si
.next:
    inc bx
    loop .square
.done:
    ret
.found:
    pop si
    ret

directions:
    db -11,-10,-9,-1,1,9,10,11
