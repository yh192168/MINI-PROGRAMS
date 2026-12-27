bits 16
cpu 8086
org 100h

; REDUCED-CHESS v1 — standalone DOS COM / human vs computer.
; Rules: ordinary piece movement, captures, one-step pawns, king capture wins.
; Deliberately omitted: check, self-check/pins, castling, pawn double-step,
; promotion, en passant, repetition and draw adjudication.
; Computer plays the first pseudo-legal move in deterministic scan order.
; This is a reduced-rules playable chess variant, not a full FIDE engine.
;
; File count includes all code, strings, tables, and the 64-byte start position.
; Runtime memory: 256-byte board at DS:1000h (part of the DOS COM segment).
; DOS interrupt 21h is the only external runtime service.

BOARD       equ 1000h
MOVE_OUT    equ 1200h

start:
    jmp main

; -------- program entry / game loop --------

main:
    mov ax,cs
    mov ds,ax
    mov es,ax
    call init_board
    mov dx,title
    mov ah,09h
    int 21h
    call draw_board

human_turn:
    mov dx,prompt
    mov ah,09h
    int 21h
    mov dx,input_buffer
    mov ah,0Ah
    int 21h

    mov al,[input_buffer+1]
    cmp al,1
    jne .move
    cmp byte [input_buffer+2],'q'
    je quit
.move:
    cmp al,4
    jne illegal_move
    mov si,input_buffer+2
    call parse_square
    jc illegal_move
    mov [from_square],ax
    call parse_square
    jc illegal_move
    mov [to_square],ax

    mov bp,[from_square]
    mov si,bp
    add si,BOARD
    mov al,[si]
    test al,al
    jns illegal_move

    mov byte [pawn_direction],1
    mov di,MOVE_OUT
    call generate_piece_moves

    mov si,MOVE_OUT
    mov al,[to_square]
    mov cx,di
    sub cx,MOVE_OUT
    jcxz illegal_move
.find_move:
    cmp byte [si],al
    je .valid_move
    inc si
    loop .find_move
    jmp illegal_move

.valid_move:
    mov bx,BOARD
    mov si,[to_square]
    cmp byte [bx+si],6
    je white_wins
    call apply_move
    xor byte [turn],1
    call draw_board
    jmp computer_turn

illegal_move:
    mov dx,illegal_text
    mov ah,09h
    int 21h
    jmp human_turn

; -------- computer turn --------

computer_turn:
    mov byte [pawn_direction],0FFh
    xor bp,bp
.scan_board:
    mov ax,bp
    test al,88h
    jnz .next_square
    mov si,bp
    add si,BOARD
    mov al,[si]
    test al,al
    jns .next_square
    mov di,MOVE_OUT
    call generate_piece_moves
    cmp di,MOVE_OUT
    ja .found_move
.next_square:
    inc bp
    cmp bp,128
    jb .scan_board

    mov dx,no_moves_text
    mov ah,09h
    int 21h
    jmp quit

.found_move:
    mov [from_square],bp
    mov al,[MOVE_OUT]
    xor ah,ah
    mov [to_square],ax
    mov bx,BOARD
    mov si,[to_square]
    cmp byte [bx+si],6
    je black_wins

    mov dx,computer_text
    mov ah,09h
    int 21h
    mov ax,[from_square]
    call print_square
    mov ax,[to_square]
    call print_square
    mov al,13
    call put_char
    mov al,10
    call put_char

    call apply_move
    xor byte [turn],1
    call draw_board
    jmp human_turn

white_wins:
    mov dx,white_wins_text
    mov ah,09h
    int 21h
    jmp quit

black_wins:
    mov dx,black_wins_text
    mov ah,09h
    int 21h

quit:
    mov ax,4C00h
    int 21h

; -------- input / output --------

; Read two coordinate characters from DS:SI.
; Return AL = rank*16+file; CF set on malformed coordinate.
parse_square:
    lodsb
    sub al,'a'
    cmp al,7
    ja .bad_square
    mov bl,al
    lodsb
    sub al,'1'
    cmp al,7
    ja .bad_square
    mov cl,4
    shl al,cl
    or al,bl
    xor ah,ah
    clc
    ret
.bad_square:
    stc
    ret

put_char:
    mov dl,al
    mov ah,02h
    int 21h
    ret

; AX low byte is an 0x88 square index.
print_square:
    push ax
    mov dl,al
    and dl,7
    add dl,'a'
    mov ah,02h
    int 21h
    pop ax
    mov cl,4
    shr al,cl
    add al,'1'
    mov dl,al
    mov ah,02h
    int 21h
    ret

; Render a compact ASCII board. Lowercase = black, uppercase = white.
; 'turn' tells which side is represented by negative board values.
draw_board:
    mov dx,files_text
    mov ah,09h
    int 21h
    mov si,BOARD+112
    mov cx,8
    mov bx,piece_chars
.row:
    push cx
    mov di,8
.column:
    mov al,[si]
    test al,al
    jz .empty
    js .negative_piece
    ; Positive piece: white only when Black is to move.
    cmp byte [turn],0
    je .upper
    jmp .lower
.negative_piece:
    neg al
    ; Negative piece: white when White is to move.
    cmp byte [turn],1
    je .upper
.lower:
    xlat
    jmp .emit
.upper:
    xlat
    sub al,32
    jmp .emit
.empty:
    mov al,'.'
.emit:
    mov dl,al
    mov ah,02h
    int 21h
    mov dl,' '
    mov ah,02h
    int 21h
    inc si
    dec di
    jnz .column
    add si,8
    mov al,13
    call put_char
    mov al,10
    call put_char
    pop cx
    loop .row
    ret

; -------- board / move handling --------

init_board:
    mov di,BOARD
    mov ax,8080h
    mov cx,128
    rep stosw
    ; Clear only the 64 on-board cells; 0x88 padding stays sentinel.
    mov di,BOARD
    mov bp,8
.row:
    xor ax,ax
    mov cx,8
    rep stosb
    add di,8
    dec bp
    jnz .row
    ; Initialize the White back rank and pawns from a 16-byte template.
    mov si,start_white_rows
    mov di,BOARD
    mov cx,16
    rep movsb
    ; Mirror them to the opposite edge and reverse piece signs for Black.
    mov si,BOARD
    mov di,BOARD+96
    mov cx,16
    rep movsb
    mov si,BOARD+96
    mov cx,16
.flip:
    neg byte [si]
    inc si
    loop .flip
    mov byte [turn],1
    ret

; Generate pseudo-legal moves for the piece at BP.
; DI points to MOVE_OUT on entry and just past the last move on return.
; Uses the signed-piece board in place; all current-side pieces are negative.
generate_piece_moves:
    mov si,bp
    add si,BOARD
    mov al,[si]
    test al,al
    jns .no_piece
    neg al
    cmp al,1
    je .pawn
    cmp al,2
    je .knight
    cmp al,3
    je .bishop
    cmp al,4
    je .rook
    cmp al,5
    je .queen
    cmp al,6
    je .king
.no_piece:
    ret
.pawn:
    mov si,pawn_dirs
    mov cx,3
    mov dh,[pawn_direction]
    mov bx,BOARD
    call pawn_moves
    ret
.knight:
    mov si,knight_dirs
    mov cx,8
    mov bx,BOARD
    call leaper_moves
    ret
.bishop:
    mov si,slider_dirs
    mov cx,4
    mov bx,BOARD
    call ray_moves
    ret
.rook:
    mov si,slider_dirs+4
    mov cx,4
    mov bx,BOARD
    call ray_moves
    ret
.queen:
    mov si,slider_dirs
    mov cx,8
    mov bx,BOARD
    call ray_moves
    ret
.king:
    mov si,slider_dirs
    mov cx,8
    mov bx,BOARD
    call leaper_moves
    ret

; Apply [from_square] -> [to_square], then reverse board signs.
; -128 sentinels and empty cells are invariant under NEG.
apply_move:
    mov si,[from_square]
    mov di,[to_square]
    mov bx,BOARD
    mov al,[bx+si]
    mov [bx+di],al
    mov byte [bx+si],0
    mov si,BOARD
    mov cx,256
.flip:
    neg byte [si]
    inc si
    loop .flip
    ret

; -------- 8086 move-generation kernels (96 bytes including tables) --------

leaper_moves:
.leaper_loop:
    lodsb
    cbw
    add ax,bp
    mov bl,al
    test byte [bx],80h
    js .leaper_next
    stosb
.leaper_next:
    loop .leaper_loop
    ret

ray_moves:
.ray_direction:
    lodsb
    cbw
    mov dx,ax
    mov ax,bp
    add ax,dx
.ray_step:
    mov bl,al
    test byte [bx],80h
    js .ray_next
    stosb
    cmp byte [bx],0
    jne .ray_next
    add ax,dx
    jmp .ray_step
.ray_next:
    loop .ray_direction
    ret

pawn_moves:
.pawn_direction:
    lodsb
    cbw
    imul dh
    add ax,bp
    mov bl,al
    cmp cx,3
    jne .pawn_capture
    cmp byte [bx],0
    jne .pawn_next
    jmp .pawn_emit
.pawn_capture:
    cmp byte [bx],0
    jle .pawn_next
.pawn_emit:
    stosb
.pawn_next:
    loop .pawn_direction
    ret

knight_dirs:
    db -33,-31,-18,-14,14,18,31,33
slider_dirs:
    db -17,-15,15,17,-16,-1,1,16
pawn_dirs:
    db 16,15,17

; -------- immutable data / state --------

title db 'REDUCED CHESS v1 / DOS COM / pseudo-legal rules only',13,10,'$'
files_text db '  a b c d e f g h',13,10,'$'
prompt db 13,10,'human> enter e2e3 (q quits): $'
illegal_text db 13,10,'Illegal move. Try again.',13,10,'$'
computer_text db 'computer: $'
white_wins_text db 13,10,'White wins by king capture.',13,10,'$'
black_wins_text db 13,10,'Black wins by king capture.',13,10,'$'
no_moves_text db 13,10,'Computer has no pseudo-legal move.',13,10,'$'
piece_chars db ' pnbrqk'
input_buffer db 5,0,6 dup(0)
from_square dw 0
to_square dw 0
turn db 1
pawn_direction db 1

start_white_rows:
    db -4,-2,-3,-5,-6,-3,-2,-4
    times 8 db -1
