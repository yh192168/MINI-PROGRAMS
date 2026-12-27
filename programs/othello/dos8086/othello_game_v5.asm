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
    xor al,al
    rep stosb
    mov di,board+11
    mov bp,8
.init:
    mov al,'.'
    mov cx,8
    rep stosb
    mov word [di],0A0Dh
    add di,2
    dec bp
    jnz .init
    mov word [board+44],0x4F58
    mov word [board+54],0x584F
    mov dh,'X'
    mov dl,'O'

.turn:
    call draw
    call find
    jnc .movehuman
    xchg dh,dl
    call find
    jc .over
%ifdef TEST_FILE_INPUT
    inc byte [passcount]
%endif
    jmp .turn

.movehuman:
    cmp dh,'X'
    jne .play
%ifndef TEST_FILE_INPUT
    push dx
    mov dl,'>'
    mov ah,2
    int 21h
    mov ah,1
    int 21h
    cmp al,'q'
    je .exit
    mov bl,al
    mov ah,1
    int 21h
    pop dx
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
    mov di,board+12
    add di,ax
    call check
    jc .turn
.play:
    call apply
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
    mov ax,4C00h
    int 21h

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
    mov al,'.'
    repne scasb
    jnz .none
    call check
    jc .scan
    ret
.none:
    stc
    ret

check:
    cmp byte [di-1],'.'
    jne .bad
    mov si,directions
.ray:
    lodsb
    cbw
    xchg ax,bp
    lea bx,[di+bp]
    inc bp
    jz .bad
    cmp [bx],dl
    jne .ray
.walk:
    add bx,bp
    cmp [bx],dh
    je .good
    cmp [bx],dl
    je .walk
    jmp .ray
.good:
    clc
    ret
.bad:
    stc
    ret

apply:
    mov cx,di
    dec cx
    mov byte [di-1],dh
    mov si,directions
.dir:
    lodsb
    cbw
    xchg ax,bp
    lea bx,[di+bp]
    inc bp
    jz .done
    cmp [bx],dl
    jne .dir
.walk:
    add bx,bp
    cmp [bx],dh
    je .flip
    cmp [bx],dl
    je .walk
    jmp .dir
.flip:
    sub bx,bp
    cmp bx,cx
    je .dir
    mov [bx],dh
    jmp .flip
.done:
    ret

score:
    xor bx,bx
    mov si,board
    mov cx,100
.count:
    lodsb
    cmp al,'X'
    je .black
    cmp al,'O'
    jne .next
    inc bh
    jmp .next
.black:
    inc bl
.next:
    loop .count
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
