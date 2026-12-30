bits 16
cpu 8086
org 0x100
; v76: map piece codes backward from the direction-table tail and reuse its zero terminator

board equ 0x7f00
state equ board+130
moves equ 0x1200
start:
    cld
    mov di,board
    mov al,0xff
    mov cx,256
    rep stosb
    xor ax,ax
    mov di,board+30
    mov dl,7
.zero:
    mov cl,9
    rep stosb
    inc di
    dec dl
    jnz .zero
    mov si,back
    mov cl,4
.top:
    lodsw
    stosw
    sub word [di-82],ax
    loop .top
    lodsb
    stosb
    sub byte [di-81],al
    cbw
input_buf equ $
    add ax,0xeb13
    mov di,board+80
    mov cl,9
.pawns:
    stosb
    mov [di-41],ah
    loop .pawns
    ; DI is board+89 after nine paired STOSB writes.
    mov byte [di-58],246
    mov byte [di-52],251
    mov byte [di+2],4
    mov byte [di+8],9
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
    lodsw
    sub ax,0x5f31
    aad
    stosb
    lodsw
    sub ax,0x5f31
    aad
    stosb

    xor dh,dh
    call generate
    jo .loop
    xor al,al
    xchg al,[bp]
    mov [bx],al
    mov dh,0xff
    call generate
    jo .quit
    xchg ax,dx
    xor al,al
    xchg al,[bp]
    mov [bx],al
    mov cl,2
.print_coordinate:
    mov al,dl
    aam
    add ax,0x5f31
    int 0x29
    xchg al,ah
    int 0x29
    xchg dl,dh
    loop .print_coordinate
    mov al,13
    int 0x29
    mov al,10
    int 0x29
    jmp .loop

.quit:
    ret

generate:
    mov bp,board
.scan:
    mov si,bp
    lodsb
    xor al,dh
    js .scan_next
    mov si,directions_end-1
    cbw
    sub si,ax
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
    xor al,dh
    sub al,dh
.oriented:
    xchg al,dl
    add bl,dl
.ray:
    mov al,[bx]
    cmp al,0xff
    je .next_direction
    test al,al
    jz .candidate
    xor al,[bp]
    jns .next_direction
    mov cl,1
.candidate:
    mov ax,bp
    mov ah,bl
    test dh,dh
    jnz .found
    cmp ax,[di-2]
    je .found
.continue:
    add bl,dl
    loop .ray
.next_direction:
    jmp short .direction
.finished:
.scan_next:
    inc bp
    jns .scan
.found:
    ret

back:
    db 1,27,24,15,18,15,24,27,1

directions:
    db 0x6b,0x6d,0
    db 0x75,0x77,0x09,0x0b,0x76,0
    db 0x09,0x0b,0x75,0x76,0x77,0x7f,0x01,0x0a,0
    db 0xf5,0xf7,0x89,0x8b,0
    db 0xff,0x81,0x8a,0xf6,0
directions_end:
