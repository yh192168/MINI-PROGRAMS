bits 16
cpu 8086
org 0x100

board equ 0x1000
state equ board+130
moves equ 0x1200
src   equ 0x1300
dst   equ 0x1301

start:
    cld
    call init
    call draw
.loop:
    mov dx,prompt
    mov ah,9
    int 0x21
    mov dx,input_buf
    mov ah,0x0a
    int 0x21
    cmp byte [input_buf+2],'q'
    je .quit
    cmp byte [input_buf+1],4
    jne .loop

    mov si,input_buf+2
    call parse_square
    mov [src],al
    add si,2
    call parse_square
    mov [dst],al

    mov byte [state+14],0
    call generate
    jc .loop
    call apply
    mov byte [state+14],0x80
    mov byte [src],0xff
    call generate
    jc .quit
    mov [src],al
    mov [dst],ah
    call apply
    call print_move
    call draw
    jmp .loop

.quit:
    int 0x20

parse_square:
    lodsw
    sub ax,0x6139
    neg al
    aad
    add al,20
    ret

apply:
    xor bh,bh
    mov bl,[src]
    mov al,[board+bx]
    mov bl,[dst]
    mov [board+bx],al
    mov bl,[src]
    mov byte [board+bx],0
    ret

print_move:
    mov di,output_buf
    mov al,[src]
    call format_square
    stosw
    mov al,[dst]
    call format_square
    stosw
    mov word [di],0x0a0d
    mov byte [di+2],'$'
    mov dx,output_buf
    mov ah,9
    int 0x21
    ret

format_square:
    sub al,20
    aam
    neg al
    add al,'9'
    add ah,'a'
    ret

draw:
    mov dx,columns
    mov ah,9
    int 0x21
    mov si,board+20
    mov bp,9
    mov bx,piece_names
    mov dh,'a'
.row:
    mov al,dh
    int 0x29
    mov al,' '
    int 0x29
    mov cx,9
.cell:
    lodsb
    mov dl,al
    and al,15
    xlat
    test dl,0x80
    jz .piece
    or al,0x20
.piece:
    int 0x29
    mov al,' '
    int 0x29
    loop .cell
    mov al,13
    int 0x29
    mov al,10
    int 0x29
    inc si
    inc dh
    dec bp
    jnz .row
    ret

init:
    mov bp,board
    mov di,bp
    mov al,0x0f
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
    cld
    mov bp,board
    mov cx,130
.scan:
    mov si,bp
    lodsb
    xor al,[state+14]
    js .scan_next
    push cx
    mov bx,piece_offsets
    xlat
    cbw
    xchg ax,si
    lea si,[bx+si]
.direction:
    lodsb
    shl al,1
    jz .finished
    mov cl,1
    jnc .step
    mov cl,9
.step:
    sar al,1
    cbw
    mov bx,bp
    test byte [bx],0x80
    jz .oriented
    neg ax
.oriented:
    xchg ax,dx
    add bx,dx
.ray:
    mov al,[bx]
    cmp al,0x0f
    je .next_direction
    test al,al
    jz .empty
    xor al,[bp]
    jns .next_direction
    mov di,1
    jmp short .candidate
.empty:
    xor di,di
.candidate:
    mov ax,bp
    mov ah,bl
    cmp byte [src],0xff
    je .found
    cmp al,[src]
    jne .continue
    cmp ah,[dst]
    je .found
.continue:
    test di,di
    jnz .next_direction
    add bx,dx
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
    db 2,3,4,5,8,5,4,3,2
piece_offsets:
    db 0
    db 16,18,20,23,31,42,51,29,31,31,31,31,38,47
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

columns:
    db '  9 8 7 6 5 4 3 2 1',13,10,'
input_buf:
    db 5,0,0,0,0,0,0
output_buf:
    times 7 db 0

piece_names:
    db '.PLNSGBRK++++HD'
prompt:
    db 'move (7g7f/q): 
input_buf:
    db 5,0,0,0,0,0,0
output_buf:
    times 7 db 0

input_buf:
    db 5,0,0,0,0,0,0
output_buf:
    times 7 db 0
