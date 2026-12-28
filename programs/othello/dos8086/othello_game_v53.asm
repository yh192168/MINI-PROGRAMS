bits 16
cpu 8086
org 100h

board equ 80h

; Rejected experiment: CL is also the remaining SCASB mailbox count in find.
; This per-ray DEC CL exhausts that count after the first invalid empty square.
; Keep this file as a measured failed experiment, not as a playable release.

; Input: @ through ~ map to squares 0..62; ? maps to square 63.
; AND AL,63 makes every other byte alias to one of those 64 squares.
; The running score starts with 3 leading 0x7f cells plus the 0x0b bias.
; It is saved around find/try because BL is also used for ray deltas.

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
    mov ax,0x0A0D
.init:
    stosw
    add di,8
    loop .init
    mov dx,0x807E
    mov [di-55],dx
    xchg dh,dl
    mov [di-45],dx

.turn:
    mov bl,0x88
    mov si,board+11
    mov cx,80
.draw:
    lodsb
    add bl,al
    int 29h
    loop .draw
    push bx
    call find
    jnc .movehuman
    xchg dh,dl
    call find
    jc .over
%ifdef TEST_FILE_INPUT
    pushf
    inc byte [passcount]
    popf
%endif

.movehuman:
    pop bx
    jz .play
%ifndef TEST_FILE_INPUT
    mov ah,1
    int 21h
%else
    mov si,[inputpos]
    lodsb
    mov [inputpos],si
%endif
    and al,63
    aam 8
    aad
    mov ch,dl
    add al,board+12
    xchg ax,di
    call try
    jc .turn
.play:
    xchg dh,dl
    jmp .turn


.over:
    pop bx
%ifdef TEST_FILE_INPUT
    push bx
    call saveresult
    pop bx
%endif
    test bl,bl
    mov al,'<'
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
    mov di,board+10
.scan:
    inc di
    mov al,0x7F
    repne scasb
    jnz .none
    call try
    jc .scan
    ret
.none:
bad_common:
    stc
    ret

; DI points one past candidate. Apply all flips if legal; CF reports invalid.
try:
    dec di
    cmp byte [di],0x7F
    jne bad_common
    mov si,directions
    mov cl,8
.ray:
    lodsb
    cbw
    xchg ax,bp
    mov bx,bp
    cmp [di+bp],dl
    jne .next
.walk:
    add bp,bx
    cmp [di+bp],dl
    je .walk
    cmp [di+bp],dh
    jne .next
.found:
    or ch,dh
    jns .valid
.flip:
    sub bp,bx
    mov [di+bp],dh
    jnz .flip
.next:
    dec cl
    jnz .ray
.done:
    cmp [di],dh
    jne bad_common
    ret
.valid:
    ret



directions db -11,-10,-9,-1,1,9,10,11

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
    mov [board+101],bl
    mov dx,resultname
    xor cx,cx
    mov ah,3Ch
    int 21h
    jc .saveerror
    mov bx,ax
    mov dx,board
    mov cx,102
    mov ah,40h
    int 21h
    mov ah,3Eh
    int 21h
    ret
.saveerror:
    mov ax,4C03h
    int 21h
%endif
