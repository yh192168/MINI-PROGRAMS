bits 16
cpu 8086
org 100h

board equ 2000h

start:
    cld
%ifdef TEST_FILE_INPUT
    call loadmoves
%endif
    mov di,board
    mov cx,100
    mov al,' '
    rep stosb
    mov di,board+19
    mov bl,8
    mov ax,0A0Dh
.init:
    stosw
    add di,8
    dec bl
    jnz .init
    mov word [board+44],0x4F58
    mov word [board+54],0x584F
    mov dx,0x584F

.turn:
    call draw
    cmp dh,'X'
    jne .cpu
    xor ah,ah
    call find
    jnc .human
    xchg dh,dl
    mov ah,1
    call find
    jc .over
%ifdef TEST_FILE_INPUT
    inc byte [passcount]
%endif
    xchg dh,dl
    jmp .turn

.cpu:
    mov ah,1
    call find
    jnc .cpu_done
    xchg dh,dl
    xor ah,ah
    call find
    jc .over
%ifdef TEST_FILE_INPUT
    inc byte [passcount]
%endif
    jmp .human

.cpu_done:
    xchg dh,dl
    jmp .turn

.human:
%ifndef TEST_FILE_INPUT
    mov ah,1
    int 21h
    mov bl,al
    mov ah,1
    int 21h
%else
    mov si,[inputpos]
    lodsb
    mov bl,al
    lodsb
    mov [inputpos],si
%endif
    sub bl,'a'
    cmp bl,7
    ja .turn
    sub al,'1'
    cmp al,7
    ja .turn
    xor al,7
    mov cl,10
    mul cl
    xor bh,bh
    add ax,bx
    mov di,board+11
    add di,ax
    mov ch,1
    call try
    jc .turn
    xchg dh,dl
    jmp .turn


.over:
%ifdef TEST_FILE_INPUT
    call saveresult
%endif
    call score
    cmp bl,bh
    mov dl,'='
    je .result
    mov dl,'X'
    ja .result
    mov dl,'O'
.result:
    mov ah,2
    int 21h
.exit:
    int 20h

draw:
    push dx
    mov bx,1
    mov cx,80
    mov dx,board+11
    mov ah,40h
    int 21h
    pop dx
    ret

; DH=current side, DL=opponent; DI points one past candidate.
find:
    mov cx,80
    mov di,board+11
.scan:
    mov al,' '
    repne scasb
    jnz .none
    dec di
    push cx
    mov ch,ah
    call try
    pop cx
    jnc .found
    inc di
    jmp .scan
.found:
    clc
    ret
.none:
    stc
    ret

; DI = candidate square. Apply all flips if legal; CF reports invalid.
try:
    cmp byte [di],' '
    jne .bad
    mov si,directions
.ray:
    lodsb
    cbw
    xchg ax,bp
    test bp,bp
    jz .done
    lea bx,[di+bp]
    cmp [bx],dl
    jne .ray
.walk:
    add bx,bp
    cmp [bx],dh
    je .found
    cmp [bx],dl
    je .walk
    jmp .ray
.found:
    test ch,ch
    jz .valid
.flip:
    sub bx,bp
    mov [bx],dh
    cmp bx,di
    jne .flip
    jmp .ray
.valid:
    clc
    ret
.done:
    cmp [di],dh
    ret
.bad:
    stc
    ret

score:
    xor bx,bx
    mov si,board
    mov cx,100
.count:
    lodsb
    sub al,'O'
    js .next
    jz .white
    inc bl
    jmp .next
.white:
    inc bh
.next:
    loop .count
    ret

directions db -11,-10,-9,-1,1,9,10,11,0

%ifdef TEST_FILE_INPUT
passcount db 0
inputpos dw inputdata
inputdata times 128 db 0
movesname db "MOVES.DAT",0
resultname db "RESULT.DAT",0

loadmoves:
    mov dx,movesname
    mov ax,3D00h
    int 21h
    jc .loaderror
    mov bx,ax
    mov cx,128
    mov dx,inputdata
    mov ah,3Fh
    int 21h
    mov ah,3Eh
    int 21h
    ret
.loaderror:
    mov ax,4C02h
    int 21h

saveresult:
    mov al,[passcount]
    mov [board+100],al
    mov dx,resultname
    xor cx,cx
    mov ah,3Ch
    int 21h
    jc .saveerror
    mov bx,ax
    mov dx,board
    mov cx,101
    mov ah,40h
    int 21h
    mov ah,3Eh
    int 21h
    ret
.saveerror:
    mov ax,4C03h
    int 21h
%endif
