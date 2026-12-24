bits 16
cpu 8086
org 0x100

; DOS COM pseudo-legal board move generator.
; 11x13 mailbox: rows 0,1,11,12 and columns 0,10 are 0xff sentinels.
; Piece low nibble: 1..8 normal pieces, 9..12 promoted minors, 13 horse, 14 dragon.
; Bit 7 marks White; XOR exposes side differences through the sign flag. Black advances toward smaller row numbers.
; Output: move_count words at 1100h; moves are (from_index,to_index) bytes at 1200h.
board       equ 0x1000
state       equ board + 143
move_count  equ 0x1100
moves       equ 0x1200

%ifdef TEST_MODE
start:
    cld
    call generate_moves
    ret
%else
start:
    cld
    call init_position
    call generate_moves
    ret
%endif

; Standard start position. Board/state are runtime RAM, not COM file data.
init_position:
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
    or al, 0x80
    stosb
    loop .top_back

    mov si, back_rank
    mov di, board + 111
    mov cx, 9
    rep movsb

    mov byte [board + 35], 135
    mov byte [board + 41], 134
    mov byte [board + 101], 6
    mov byte [board + 107], 7

    mov al, 129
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
    mov word [move_count], 0
    mov di, moves
    mov si, board
    mov cx, 143
.scan:
    lodsb
    mov dl, al
    and al, 0x0f
    dec al
    cmp al, 13
    ja .scan_next
    xor dl, [state + 14]
    js .scan_next
    mov bp, si
    dec bp
    call gen_piece
.scan_next:
    loop .scan

    ret

; BP = source square address, DL = raw piece code.
; Preserve only SI/CX, the outer scan cursor/count. DI is the shared output cursor.
gen_piece:
    push cx
    push si

    ; AL already holds (piece kind - 1) from the validated board scan.
    mov bx, piece_offsets
    xlat
    mov ah, (directions - $ + 0x100) >> 8
    mov si, ax

.direction:
    mov al, [si]
    inc si
    shl al, 1
    jz .finished
    mov cl, 1
    jnc .step
    mov cl, 9
.step:
    sar al, 1
    cbw

    ; All movement lists are left/right symmetric. Negating every
    ; vector for White mirrors forward/backward and only swaps symmetric sides.
    test byte [bp], 0x80
    jz .oriented
    neg ax
.oriented:
    mov dx, ax
    mov bx, bp
    add bx, dx

.ray:
    mov al, [bx]
    cmp al, 0xff
    je .next_direction
    test al, al
    jz .emit
    xor al, [bp]
    jns .next_direction

.emit:
    mov ax, bp
    mov ah, bl
    stosw
    inc word [move_count]

    ; An occupied destination was an enemy capture; either way the ray ends.
    cmp byte [bx], 0
    jne .next_direction
    dec cl
    jz .next_direction
    add bx, dx
    jmp .ray

.next_direction:
    jmp short .direction

.finished:
    pop si
    pop cx
    ret

back_rank:
    db 2, 3, 4, 5, 8, 5, 4, 3, 2

; Each piece descriptor is a byte offset into a zero-terminated direction list.
; Direction bytes use signed 7-bit deltas; bit 7 marks a sliding ray.
; The value zero terminates a list. Promoted minors share the Gold list.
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

; Negative TIMES is a deliberate assembly-time error if the table crosses a page.
times -(((directions - $ + 0x100) >> 8) != ((directions - $ + 0x100 + 48) >> 8)) db 0

piece_offsets:
    db (directions - $ + 0x100 + 0) & 0xff, (directions - $ + 0x100 + 2) & 0xff
    db (directions - $ + 0x100 + 4) & 0xff, (directions - $ + 0x100 + 7) & 0xff
    db (directions - $ + 0x100 + 13) & 0xff, (directions - $ + 0x100 + 20) & 0xff
    db (directions - $ + 0x100 + 25) & 0xff, (directions - $ + 0x100 + 30) & 0xff
    db (directions - $ + 0x100 + 13) & 0xff, (directions - $ + 0x100 + 13) & 0xff
    db (directions - $ + 0x100 + 13) & 0xff, (directions - $ + 0x100 + 13) & 0xff
    db (directions - $ + 0x100 + 39) & 0xff, (directions - $ + 0x100 + 48) & 0xff
