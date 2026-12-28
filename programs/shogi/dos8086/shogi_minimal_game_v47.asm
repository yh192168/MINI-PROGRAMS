bits 16
cpu 8086
org 0x100
; REJECTED v47: 335 B, but removing the CPU bypass branch prevents CPU moves.
; This source is retained as a failed size-only experiment; do not use as a game.
; v47 experiment: compare against an untouched board sentinel.

board equ 0x1000
state equ board+130
moves equ 0x1200
start:
    cld
    mov bp,board
    mov di,bp
    mov al,0xc0
    mov cx,130
    rep stosb
    xor ax,ax
    mov di,board+20
    mov dl,9
.zero:
    mov cl,9
    rep stosb
    inc di
    dec dl
    jnz .zero
    mov si,back
    mov di,board+20
    mov cl,9
.top:
    lodsb
    or al,0xc0
    stosb
    loop .top
    mov si,back
    mov di,board+100
    mov cl,9
    rep movsb
    mov byte [bp+31],219
    mov byte [bp+37],228
    mov byte [bp+91],36
    mov byte [bp+97],27
    mov al,193
    mov di,board+40
    mov cl,9
    rep stosb
    mov al,1
    mov di,board+80
    mov cl,9
    rep stosb
.loop:
    mov dx,input_buf
    mov ah,0x0a
    int 0x21
    mov si,input_buf+1
    lodsw
    cmp ax,0x7101
    je .quit
    cmp al,4
    jne .loop
    dec si
    mov di,si
    call parse_square
    stosb
    call parse_square
    stosb

    xor dh,dh
    call generate
    jc .loop
    call apply
    mov di,board+130
    mov dh,0xc0
    call generate
    jc .quit
    xchg ax,dx
    call apply
    call print_move
    jmp .loop

.quit:
    int 0x20

parse_square:
    lodsw
    sub ax,0x5f31
    aad
    ret

apply:
    xor al,al
    xchg al,[bp]
    mov [bx],al
    ret

print_move:
    mov al,dl
    call format_square
    mov al,dh
    call format_square
    mov al,13
    int 0x29
    mov al,10
    int 0x29
    ret

format_square:
    aam
    add ax,0x5f31
    int 0x29
    xchg al,ah
    int 0x29
    ret

generate:
    mov bp,board
    mov cx,130
.scan:
    mov si,bp
    lodsb
    xor al,dh
    js .scan_next
    push cx
    mov si,directions-1
    cbw
    add si,ax
.direction:
    lodsb
    shl al,1
    jz .finished
    mov cl,1
    jnc .step
    mov cl,9
.step:
    sar al,1
    mov bx,bp
    test dh,dh
    jz .oriented
    neg al
.oriented:
    xchg al,dl
    add bl,dl
.ray:
    mov al,[bx]
    cmp al,0xc0
    je .next_direction
    test al,al
    jz .candidate
    xor al,[bp]
    jns .next_direction
    xor dl,dl
.candidate:
    mov ax,bp
    mov ah,bl
    cmp ax,[di-2]
    je .found
.continue:
    test dl,dl
    jz .next_direction
    add bl,dl
    loop .ray
.next_direction:
    jmp short .direction
.finished:
    pop cx
.scan_next:
    inc bp
    loop .scan
    stc
    ret
.found:
    pop cx
    clc
    ret

back:
    db 3,5,8,16,14,16,8,5,3
input_buf equ back+2
src equ input_buf+2
dst equ input_buf+3
    db 0
directions:
    db 0x76,0
    db 0xf6,0
    db 0x6b,0x6d,0
    db 0x75,0x76,0x77,0x09,0x0b,0
    db 0x09,0x0b
    db 0x75,0x76,0x77,0x7f,0x01,0x0a,0
    db 0x76,0x7f,0x01,0x0a
    db 0xf5,0xf7,0x89,0x8b,0
    db 0x75,0x77,0x09,0x0b
    db 0xf6,0xff,0x81,0x8a,0

