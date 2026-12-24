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
    mov al, [piece_offsets + bx]
    xor ah, ah
    mov di, directions
    add di, ax

.direction:
    mov al, [di]
    or al, al
    jz .finished
    inc di
    mov cl, 1
    test al, 0x80
    jz .step
    mov cl, 9
.step:
    and al, 0x7f
    shl al, 1
    sar al, 1
    cbw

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
    jmp short .direction

.finished:
    pop di
    pop si
    pop dx
    pop cx
    pop bx
    pop ax
    ret

back_rank:
    db 2, 3, 4, 5, 8, 5, 4, 3, 2

; Each piece descriptor is a byte offset into a zero-terminated direction list.
; Direction bytes use signed 7-bit deltas; bit 7 marks a sliding ray.
; The value zero terminates a list. Promoted minors share the Gold list.
piece_offsets:
    db 0, 2, 4, 7, 13, 20, 25, 30, 13, 13, 13, 13, 39, 48

directions:
    db 0x75, 0                         ; Pawn: -11
    db 0xF5, 0                         ; Lance: slide -11
    db 0x69, 0x6B, 0                  ; Knight: -23, -21
    db 0x74, 0x75, 0x76, 0x0A, 0x0C, 0
    db 0x74, 0x75, 0x76, 0x7F, 0x01, 0x0B, 0
    db 0xF4, 0xF6, 0x8A, 0x8C, 0
    db 0xF5, 0xFF, 0x81, 0x8B, 0
    db 0x74, 0x75, 0x76, 0x7F, 0x01, 0x0A, 0x0B, 0x0C, 0
    db 0xF4, 0xF6, 0x8A, 0x8C, 0x75, 0x7F, 0x01, 0x0B, 0
    db 0xF5, 0xFF, 0x81, 0x8B, 0x74, 0x76, 0x0A, 0x0C, 0

out_ptr:
    dw moves
