bits 16
cpu 8086
org 100h

board equ 2000h

start:
%ifdef TEST_FILE_INPUT
    call loadmoves
%endif
    mov di,board
    mov cx,100
    mov al,0x7F
    rep stosb
    mov di,board+19
    mov cl,8
    mov ax,0x817D
.init:
    stosw
    add di,8
    loop .init
    mov dx,0x807E
    mov [di-55],dx
    xchg dh,dl
    mov [di-45],dx

.turn:
    mov si,board+11
    mov cx,80
    mov bx,translation-0x7D
.draw:
    lodsb
    xlat
    int 29h
    loop .draw
    call find
    jnc .movehuman
    xchg dh,dl
    call find
    jc .over
%ifdef TEST_FILE_INPUT
    inc byte [passcount]
%endif

.movehuman:
    or dh,dh
    js .play
%ifndef TEST_FILE_INPUT
    mov ah,1
    int 21h
%else
    mov si,[inputpos]
    lodsb
    mov [inputpos],si
%endif
    sub al,'0'
    cmp al,63
    ja .turn
    aam 8
    aad
    mov ch,0x80
    add ax,board+11
    xchg ax,di
    call try
    jc .turn
.play:
    xchg dh,dl
    jmp .turn


.over:
%ifdef TEST_FILE_INPUT
    call saveresult
%endif
    mov bl,0x64
    mov si,board
    mov cl,100
.count:
    lodsb
    add bl,al
    loop .count
    mov al,'<'
    test bl,bl
    js .result
    mov al,'='
    jz .result
    inc ax
.result:
%ifndef TEST_FILE_INPUT
    int 29h
%else
    mov dl,al
    mov ah,2
    int 21h
%endif
.exit:
    ret


; DH=current side, DL=opponent; DI points one past candidate.
find:
    mov cl,80
    mov di,board+11
.scan:
    mov al,0x7F
    repne scasb
    jnz .none
    dec di
    call try
    jc .scan
    ret
.none:
    stc
    ret

; DI = candidate square. Apply all flips if legal; CF reports invalid.
try:
    cmp byte [di],0x7F
    jne .bad
    mov si,directions
.ray:
    lodsb
    cbw
    xchg ax,bp
    inc bp
    jz .done
    mov bx,bp
    cmp [di+bp],dl
    jne .ray
.walk:
    add bp,bx
    cmp [di+bp],dh
    je .found
    cmp [di+bp],dl
    je .walk
    jmp .ray
.found:
    or ch,dh
    jns .valid
.flip:
    sub bp,bx
    mov [di+bp],dh
    jnz .flip
    jmp .ray
.valid:
    ret
.done:
    cmp [di],dh
    jne .bad
    ret
.bad:
    inc di
    stc
    ret


directions db -12,-11,-10,-2,0,8,9,10,-1
translation db 13,'<','=','>',10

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
