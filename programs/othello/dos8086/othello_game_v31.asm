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
    xor al,al
    rep stosb
    mov di,board+19
    mov cl,8
    mov ax,0CDD0h
.init:
    stosw
    add di,8
    loop .init
    mov ax,0xFF01
    mov [board+44],ax
    xchg al,ah
    mov [board+54],ax
    mov dx,ax

.turn:
    mov si,board+11
    mov cx,80
.draw:
    lodsb
    add al,'='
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
    ; intentional fall-through into .movehuman

.movehuman:
    cmp dh,1
    jne .play
%ifndef TEST_FILE_INPUT
    mov ah,1
    int 21h
    xchg al,bl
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
    mov cx,0x010A
    mul cl
    add al,bl
    mov di,board+11
    add di,ax
    call try
    jc .turn
.play:
    xchg dh,dl
    jmp .turn


.over:
%ifdef TEST_FILE_INPUT
    call saveresult
%endif
    mov bl,24
    mov si,board
    mov cl,100
.count:
    lodsb
    add bl,al
    loop .count
    test bl,bl
    mov dl,'='
    je .result
    mov dl,'>'
    jns .result
    mov dl,'<'
.result:
    mov ah,2
    int 21h
.exit:
    ret


; DH=current side, DL=opponent; DI points one past candidate.
find:
    mov cl,80
    mov di,board+11
.scan:
    mov al,'='
    repne scasb
    jnz .none
    dec di
    call try
    jc .retry
    ret
.retry:
    inc di
    jmp .scan
.none:
    stc
    ret

; DI = candidate square. Apply all flips if legal; CF reports invalid.
try:
    cmp byte [di],0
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
    cmp dh,0FFh
    je .flip
    test ch,ch
    jz .valid
.flip:
    sub bp,bx
    mov [di+bp],dh
    jnz .flip
    jmp .ray
.valid:
    ret
.done:
    ; Empty=0, Human=1, CPU=255. Both sides compare above empty,
    ; so CMP carry itself is the no-legal-move return flag.
    cmp [di],dh
    ret
.bad:
    stc
    ret


directions db -12,-11,-10,-2,0,8,9,10,-1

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
