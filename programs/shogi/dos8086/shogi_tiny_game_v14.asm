; Experimental compact DOS COM interaction prototype.
; This is NOT standard Shogi: human input is trusted, captures are discarded,
; and promotion, drops/hands, sliding movement, king safety, checkmate and
; repetition are omitted. The computer returns the first available one-step
; pseudo-legal destination. Coordinates are file/row digits, e.g. 2625; the mailbox uses a 15-byte row stride.
bits 16
cpu 8086
org 0x100

board equ 0x1000

start:
    cld
    mov bp,board
    mov di,board
    mov al,0x80
    mov cx,165
    rep stosb
    xor ax,ax
    mov di,board+30
    mov dx,9
.zero:
    mov cl,9
    rep stosb
    add di,6
    dec dx
    jnz .zero
    mov si,back
    mov di,board+30
    mov cl,9
.top:
    lodsb
    or al,0x80
    stosb
    loop .top
    mov si,back
    mov di,board+150
    mov cl,9
    rep movsb
    mov byte [bp+46],135
    mov byte [bp+52],134
    mov byte [bp+136],6
    mov byte [bp+142],7
    mov al,129
    mov di,board+60
    mov cl,9
    rep stosb
    mov al,1
    mov di,board+120
    mov cl,9
    rep stosb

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
    jc .loop
    call generate
    test ax,ax
    jz .quit
    xchg ax,dx
    mov ah,0x80
    call apply
    mov di,input_buf+2
    mov al,dl
    call format_square
    stosw
    mov al,dh
    call format_square
    stosw
    mov dx,input_buf+2
    mov ah,9
    int 0x21
    jmp short .loop
.quit:
    ret

parse_square:
    lodsw
    aad 15
    add al,30
    ret

apply:
    mov bx,board
    add bl,dl
    mov al,[bx]
    xchg al,ah
    or ah,ah
    jz .invalid
    xor al,ah
    js .invalid
    mov bl,dh
    mov cl,[bx]
    or cl,cl
    jz .store
    xor cl,ah
    jns .invalid
.store:
    mov [bx],ah
    mov bl,dl
    mov byte [bx],0
    ret
.invalid:
    stc
    ret

format_square:
    sub al,30
    aam 15
    add ax,0x3030
    ret

generate:
    mov bp,board
    mov cx,165
.scan:
    mov al,[bp]
    xor al,0x80
    js .scan_next
    mov bx,piece_offsets-1
    xlat
    cbw
    xchg ax,si
    add si,bx
.direction:
    lodsb
    test al,al
    jz .finished
    cbw
    xchg ax,bx
    add bx,bp
.ray:
    test byte [bx],0x80
    jnz .next_direction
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
    db 0x0f,0
    db 0x1d,0x1f,0
    db 0x10,0x0f,0x0e,0xf2,0xf0,0
    db 0xf2,0xf0
    db 0x10,0x0f,0x0e,0x01,0xff,0xf1,0
    db 0xf0,0xf2,0x0e,0x10,0
    db 0xf1,0xff,0x01,0x0f,0
piece_offsets:
    db 0xe3,0xe3,0xe5,0xe8,0xf0,0xf7,0xfc,0xee

input_buf:
    db 5,0,0,0,0,0,13,10,0x24
