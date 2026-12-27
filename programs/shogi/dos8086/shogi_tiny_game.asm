bits 16
cpu 8086
org 0x100

board equ 0x1000

start:
    cld
    call init
.loop:
    mov dx,input_buf
    mov ah,0x0a
    int 0x21
    mov si,input_buf+2
    call parse_square
    mov dl,al
    call parse_square
    mov dh,al

    call apply
    call generate
    test ax,ax
    jz .quit
    xchg ax,dx
    call apply
    call print_move
    jmp .loop

.quit:
    ret

parse_square:
    lodsw
    sub ax,0x3030
    mov bl,ah
    mov cl,10
    mul cl
    add al,bl
    add al,20
    ret

apply:
    xor bh,bh
    mov bl,dl
    mov al,[board+bx]
    mov bl,dh
    mov [board+bx],al
    mov bl,dl
    mov byte [board+bx],0
    ret

print_move:
    mov di,input_buf+2
    mov al,dl
    call format_square
    stosw
    mov al,dh
    call format_square
    stosw
    mov byte [di],' '
    mov byte [di+1],'
    mov dx,input_buf+2
    mov ah,9
    int 0x21
    ret

format_square:
    sub al,20
    aam
    add ax,0x3030
    xchg al,ah
    ret

init:
    mov bp,board
    mov di,bp
    mov al,0x80
    mov cx,130
    rep stosb
    xor ax,ax
    mov di,board+20
    mov dx,9
.zero:
    mov cl,9
    rep stosb
    inc di
    dec dx
    jnz .zero
    mov si,back
    mov di,board+20
    mov cl,9
.top:
    lodsb
    or al,0x80
    stosb
    loop .top
    mov si,back
    mov di,board+100
    mov cl,9
    rep movsb
    mov byte [bp+31],135
    mov byte [bp+37],134
    mov byte [bp+91],6
    mov byte [bp+97],7
    mov al,129
    mov di,board+40
    mov cl,9
    rep stosb
    mov al,1
    mov di,board+80
    mov cl,9
    rep stosb
    ret

generate:
    mov bp,board
    mov cx,130
.scan:
    mov si,bp
    lodsb
    xor al,0x80
    js .scan_next
    mov bx,piece_offsets-1
    xlat
    cbw
    xchg ax,si
    lea si,[bx+si]
.direction:
    lodsb
    test al,al
    jz .finished
    cbw
    xchg ax,dx
    mov bx,bp
    add bx,dx
.ray:
    mov al,[bx]
    test al,al
    jz .emit
    js .next_direction
.emit:
    mov ax,bp
    mov ah,bl
    ret
.next_direction:
    jmp short .direction
.finished:
.scan_next:
    inc bp
    loop .scan
    xor ax,ax
    ret

back:
    db 2,3,4,5,8,5,4,3,2
directions:
    db 0x0a,0
    db 0x13,0x15,0
    db 0x0b,0x0a,0x09,0xf7,0xf5,0
    db 0xf7,0xf5
    db 0x0b,0x0a,0x09,0x01,0xff,0xf6,0
    db 0xf5,0xf7,0x09,0x0b,0
    db 0xf6,0xff,0x01,0x0a,0
piece_offsets:
    db 0xe3,0xe3,0xe5,0xe8,0xf0,0xf7,0xfc,0xee

input_buf:
    db 5,0,0,0,0,0,0,0

    mov dx,input_buf+2
    mov ah,9
    int 0x21
    ret

format_square:
    sub al,20
    aam
    add ax,0x3030
    xchg al,ah
    ret

init:
    mov bp,board
    mov di,bp
    mov al,0x80
    mov cx,130
    rep stosb
    xor ax,ax
    mov di,board+20
    mov dx,9
.zero:
    mov cl,9
    rep stosb
    inc di
    dec dx
    jnz .zero
    mov si,back
    mov di,board+20
    mov cl,9
.top:
    lodsb
    or al,0x80
    stosb
    loop .top
    mov si,back
    mov di,board+100
    mov cl,9
    rep movsb
    mov byte [bp+31],135
    mov byte [bp+37],134
    mov byte [bp+91],6
    mov byte [bp+97],7
    mov al,129
    mov di,board+40
    mov cl,9
    rep stosb
    mov al,1
    mov di,board+80
    mov cl,9
    rep stosb
    ret

generate:
    mov bp,board
    mov cx,130
.scan:
    mov si,bp
    lodsb
    xor al,0x80
    js .scan_next
    mov bx,piece_offsets-1
    xlat
    cbw
    xchg ax,si
    lea si,[bx+si]
.direction:
    lodsb
    test al,al
    jz .finished
    cbw
    xchg ax,dx
    mov bx,bp
    add bx,dx
.ray:
    mov al,[bx]
    test al,al
    jz .emit
    js .next_direction
.emit:
    mov ax,bp
    mov ah,bl
    ret
.next_direction:
    jmp short .direction
.finished:
.scan_next:
    inc bp
    loop .scan
    xor ax,ax
    ret

back:
    db 2,3,4,5,8,5,4,3,2
directions:
    db 0x0a,0
    db 0x0a,0
    db 0x13,0x15,0
    db 0x0b,0x0a,0x09,0xf7,0xf5,0
    db 0xf7,0xf5
    db 0x0b,0x0a,0x09,0x01,0xff,0xf6,0
    db 0xf5,0xf7,0x09,0x0b,0
    db 0xf6,0xff,0x01,0x0a,0
piece_offsets:
    db 0xe1,0xe3,0xe5,0xe8,0xf0,0xf7,0xfc,0xee

input_buf:
    db 5,0,0,0,0,0,0,0,0
