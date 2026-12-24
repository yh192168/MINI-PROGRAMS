bits 16
cpu 8086
org 0x100

; DOS COM pseudo-legal board move generator.
; 11x13 mailbox: rows 0,1,11,12 and columns 0,10 are 0xff sentinels.
; Piece low nibble: 1..8 normal pieces, 9..12 promoted minors, 13 horse, 14 dragon.
; Bit 4 marks White. Black advances toward smaller row numbers.
; Output: move_count words at 1100h; moves are (from_index,to_index) bytes at 1200h.
board       equ 0x1000
state       equ board + 143
move_count  equ 0x1100
moves       equ 0x1200

%ifdef TEST_MODE
start:
    call generate_moves
    ret
%else
start:
    call init_position
    call generate_moves
    ret
%endif

; Standard start position. Board/state are runtime RAM, not COM file data.
init_position:
    cld
    mov di, board
    mov al, 0xff
    mov cx, 143
    rep stosb

    xor ax, ax
    mov di, board + 22
    mov bp, 9
.zero_rows:
    inc di
    mov cx, 9
    rep stosb
    inc di
    dec bp
    jnz .zero_rows

    mov si, back_rank
    mov di, board + 23
    mov cx, 9
.top_back:
    lodsb
    or al, 16
    stosb
    loop .top_back

    mov si, back_rank
    mov di, board + 111
    mov cx, 9
    rep movsb

    mov byte [board + 35], 23
    mov byte [board + 41], 22
    mov byte [board + 101], 6
    mov byte [board + 107], 7

    mov al, 17
    mov di, board + 45
    mov cx, 9
    rep stosb
    mov al, 1
    mov di, board + 89
    mov cx, 9
    rep stosb

    xor ax, ax
    mov di, state
    mov cx, 15
    rep stosb
    ret

; Scan the 143-byte mailbox. Only pieces belonging to side-to-move generate.
; SI/CX are the outer scan cursor/count; gen_piece preserves them.
generate_moves:
    push ax
    push bx
    push cx
    push dx
    push si
    push di
    push bp

    mov word [move_count], 0
    mov word [out_ptr], moves
    mov si, board
    mov cx, 143
.scan:
    lodsb
    cmp al, 0xff
    je .scan_next
    test al, al
    jz .scan_next
    test al, 16
    jnz .piece_white
    cmp byte [state + 14], 0
    jne .scan_next
    jmp .same_side
.piece_white:
    cmp byte [state + 14], 1
    jne .scan_next
.same_side:
    mov dl, al
    mov bp, si
    dec bp
    call gen_piece
.scan_next:
    loop .scan

    pop bp
    pop di
    pop si
    pop dx
    pop cx
    pop bx
    pop ax
    ret

; BP = source square address, DL = raw piece code.
; DX, SI, DI, BX, CX, AX are scratch and restored for the caller.
gen_piece:
    push ax
    push bx
    push cx
    push dx
    push si
    push di

    mov al, dl
    and al, 0x0f
    dec al
    xor ah, ah
    mov bx, ax
    shl bx, 1
    mov al, [piece_meta + bx]
    mov dh, [piece_meta + bx + 1]
    xor ah, ah
    shl ax, 1
    mov di, directions
    add di, ax

.direction:
    mov al, [di]
    cbw
    inc di
    mov cl, [di]
    inc di

    ; Direction vectors are stored from Black's perspective. Mirror every
    ; rank-changing vector for White; horizontal +/-1 vectors stay unchanged.
    test byte [bp], 16
    jz .oriented
    cmp ax, 1
    je .oriented
    cmp ax, -1
    je .oriented
    neg ax
.oriented:
    mov si, ax
    mov bx, bp
    add bx, si

.ray:
    mov al, [bx]
    cmp al, 0xff
    je .next_direction
    test al, al
    jz .emit
    mov ah, al
    and ah, 16
    mov al, [bp]
    and al, 16
    cmp ah, al
    je .next_direction

.emit:
    push bx
    push di
    mov di, [out_ptr]
    mov ax, bp
    sub ax, board
    mov [di], al
    mov ax, bx
    sub ax, board
    mov [di + 1], al
    add di, 2
    mov [out_ptr], di
    inc word [move_count]
    pop di
    pop bx

    ; An occupied destination was an enemy capture; either way the ray ends.
    cmp byte [bx], 0
    jne .next_direction
    dec cl
    jz .next_direction
    add bx, si
    jmp .ray

.next_direction:
    dec dh
    jnz .direction

    pop di
    pop si
    pop dx
    pop cx
    pop bx
    pop ax
    ret

back_rank:
    db 2, 3, 4, 5, 8, 5, 4, 3, 2

; Each piece descriptor is (direction-pair offset, direction count).
; Each direction record is (signed mailbox delta, maximum ray length).
; Length 1 is a step; length 9 is a slide, stopped by a sentinel or occupant.
piece_meta:
    db 0,1       ; 1 pawn
    db 1,1       ; 2 lance
    db 2,2       ; 3 knight
    db 4,5       ; 4 silver
    db 9,6       ; 5 gold
    db 15,4      ; 6 bishop
    db 19,4      ; 7 rook
    db 23,8      ; 8 king
    db 9,6       ; 9 promoted pawn
    db 9,6       ; 10 promoted lance
    db 9,6       ; 11 promoted knight
    db 9,6       ; 12 promoted silver
    db 31,8      ; 13 horse
    db 39,8      ; 14 dragon

directions:
    db -11,1
    db -11,9
    db -23,1, -21,1
    db -12,1, -11,1, -10,1, 10,1, 12,1
    db -12,1, -11,1, -10,1, -1,1, 1,1, 11,1
    db -12,9, -10,9, 10,9, 12,9
    db -11,9, -1,9, 1,9, 11,9
    db -12,1, -11,1, -10,1, -1,1, 1,1, 10,1, 11,1, 12,1
    db -12,9, -10,9, 10,9, 12,9, -11,1, -1,1, 1,1, 11,1
    db -11,9, -1,9, 1,9, 11,9, -12,1, -10,1, 10,1, 12,1

out_ptr:
    dw moves
