bits 16
cpu 8086
org 100h

; Complete human-vs-CPU Othello game.
; Target: single-file DOS COM, original Intel 8086 instruction set.
; X is human, O is CPU. CPU selects the first legal square in row-major order.
; Board: 10x10 mailbox at 2000h; X='X', O='O', empty='.', border=02h.
; Input is a1..h8 (a1 bottom-left), one line per move; q quits.

board equ 2000h

start:
    cld
%ifdef TEST_FILE_INPUT
    call loadmoves
%endif
    mov di,board
    mov cx,100
    mov al,2
    rep stosb
    mov di,board+11
    mov bp,8
.initrow:
    mov al,'.'
    mov cx,8
    rep stosb
    add di,2
    dec bp
    jnz .initrow

    mov byte [board+44],'X'
    mov byte [board+55],'X'
    mov byte [board+45],'O'
    mov byte [board+54],'O'

.turn:
    call draw
    mov dh,[side]
    mov dl,0A7h
    sub dl,dh
    call find
    jnc .hasmove

    xor byte [side],17h
    mov dh,[side]
    mov dl,0A7h
    sub dl,dh
    call find
    jc .gameover
%ifdef TEST_FILE_INPUT
    inc byte [passcount]
%endif
    mov dx,passmsg
    mov ah,9
    int 21h
    jmp .turn

.hasmove:
    cmp byte [side],'X'
    jne .cpu
%ifndef TEST_FILE_INPUT
    mov dx,prompt
    mov ah,9
    int 21h
    mov dx,inputbuf
    mov ah,0Ah
    int 21h
    mov al,[inputbuf+2]
    cmp al,'q'
    je .exit
    cmp byte [inputbuf+1],2
    jne .turn
    mov [inputchar],al
    mov al,[inputbuf+3]
%else
    mov si,[inputpos]
    lodsb
    mov [inputchar],al
    lodsb
    mov [inputpos],si
%endif
    sub al,'1'
    cmp al,7
    ja .turn
    mov ah,0
    neg al
    add al,7
    mov cl,10
    mul cl
    mov bl,[inputchar]
    sub bl,'a'
    cmp bl,7
    ja .turn
    xor bh,bh
    add ax,bx
    mov di,board+12
    add di,ax
    mov dh,[side]
    mov dl,0A7h
    sub dl,dh
    call check
    jc .illegal
    jmp .move

.cpu:
.move:
    call apply
    xor byte [side],17h
    jmp .turn

.illegal:
    mov dx,illegalmsg
    mov ah,9
    int 21h
    jmp .turn

.gameover:
%ifdef TEST_FILE_INPUT
    call saveresult
%endif
    call score
    cmp bl,bh
    je .draw
    jb .owins
    mov dx,xwins
    jmp .result
.owins:
    mov dx,owins
    jmp .result
.draw:
    mov dx,drawmsg
.result:
    mov ah,9
    int 21h
.exit:
    mov ax,4C00h
    int 21h

draw:
    mov dx,header
    mov ah,9
    int 21h
    mov si,board+11
    mov bl,8
.row:
    mov dl,bl
    add dl,'0'
    mov ah,2
    int 21h
    mov dl,' '
    int 21h
    mov cx,8
.cell:
    mov dl,[si]
    int 21h
    inc si
    loop .cell
    add si,2
    mov dl,13
    int 21h
    mov dl,10
    int 21h
    dec bl
    jnz .row
    ret

; Find the first legal square. DI is returned one byte past the square.
; DH=current side tag; DL=opponent tag. CF=1 means no legal move.
find:
    mov cx,100
    mov di,board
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

; Check the candidate at DI-1. CF=0 legal, CF=1 illegal.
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

; DI is one byte past the selected square; DH/DL are current/opponent tags.
apply:
    mov cx,di
    dec cx
    mov bx,cx
    mov [bx],dh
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

; Count final X in BL and O in BH.
score:
    xor bx,bx
    mov si,board+11
    mov bp,8
.row:
    mov cx,8
.cell:
    mov al,[si]
    cmp al,'X'
    je .black
    cmp al,'O'
    je .white
    jmp .next
.black:
    inc bl
    jmp .next
.white:
    inc bh
.next:
    inc si
    loop .cell
    add si,2
    dec bp
    jnz .row
    ret

side db 'X'
%ifdef TEST_FILE_INPUT
; Test-only deterministic input and final-state export; excluded from release COM.
loadmoves:
    mov dx,movesname
    mov ax,3D00h
    int 21h
    jc .error
    mov bx,ax
    mov cx,128
    mov dx,inputdata
    mov ah,3Fh
    int 21h
    mov ah,3Eh
    int 21h
    ret
.error:
    mov ax,4C02h
    int 21h

saveresult:
    mov al,[passcount]
    mov [board+100],al
    mov dx,resultname
    xor cx,cx
    mov ah,3Ch
    int 21h
    jc .error
    mov bx,ax
    mov dx,board
    mov cx,101
    mov ah,40h
    int 21h
    mov ah,3Eh
    int 21h
    ret
.error:
    mov ax,4C03h
    int 21h
%endif
directions db -12,-11,-10,-2,8,9,10,0,-1
header db "  abcdefgh",13,10,'
prompt db 13,10,"X a1-h8> $"
%ifndef TEST_FILE_INPUT
inputbuf db 3,0,3 dup(0)
%endif
inputchar db 0
%ifdef TEST_FILE_INPUT
passcount db 0
inputpos dw 0
inputdata times 128 db 0
movesname db "MOVES.DAT",0
resultname db "RESULT.DAT",0
%endif
passmsg db "PASS",13,10,'$'
illegalmsg db "Illegal",13,10,'
xwins db 13,10,"X wins",13,10,'$'
owins db 13,10,"O wins",13,10,'$'
drawmsg db 13,10,"Draw",13,10,'$'

prompt db 13,10,"X move (a1-h8, q quits): $"
%ifndef TEST_FILE_INPUT
inputbuf db 3,0,3 dup(0)
%endif
inputchar db 0
%ifdef TEST_FILE_INPUT
passcount db 0
inputpos dw 0
inputdata times 128 db 0
movesname db "MOVES.DAT",0
resultname db "RESULT.DAT",0
%endif
passmsg db "PASS",13,10,'$'
illegalmsg db "Illegal move",13,10,'$'
xwins db 13,10,"X wins",13,10,'$'
owins db 13,10,"O wins",13,10,'$'
drawmsg db 13,10,"Draw",13,10,'$'

xwins db 13,10,"X wins",13,10,'$'
owins db 13,10,"O wins",13,10,'$'
drawmsg db 13,10,"Draw",13,10,'$'

prompt db 13,10,"X move (a1-h8, q quits): $"
%ifndef TEST_FILE_INPUT
inputbuf db 3,0,3 dup(0)
%endif
inputchar db 0
%ifdef TEST_FILE_INPUT
passcount db 0
inputpos dw 0
inputdata times 128 db 0
movesname db "MOVES.DAT",0
resultname db "RESULT.DAT",0
%endif
passmsg db "PASS",13,10,'$'
illegalmsg db "Illegal move",13,10,'$'
xwins db 13,10,"X wins",13,10,'$'
owins db 13,10,"O wins",13,10,'$'
drawmsg db 13,10,"Draw",13,10,'$'
