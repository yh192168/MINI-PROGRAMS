bits 16
cpu 8086
org 0x100

; DOS COM pseudo-legal board move generator.
; 11x13 mailbox: rows 0,1,11,12 and columns 0,10 are 0x0f sentinels.
; Piece low nibble: 1..8 normal pieces, 9..12 promoted minors, 13 horse, 14 dragon.
; Bit 7 marks White; XOR exposes side differences through the sign flag. Black advances toward smaller row numbers.
; Output: (from_index,to_index) byte pairs at 1200h, terminated by (0,0).
board       equ 0x1000
state       equ board + 143
moves       equ 0x1200

%ifdef TEST_MODE
start:
    ; Contract: DOS startup enters with DF=0; omitting CLD saves one byte.
    jmp generate_moves
%else
start:
    ; Contract: DOS startup enters with DF=0; omitting CLD saves one byte.
    jmp init_position
%endif

; Standard start position. Board/state are runtime RAM, not COM file data.
init_position:
    mov di, board
    mov al, 0x0f
    mov cl, 143
    rep stosb

    xor ax, ax
    mov di, board + 22
    mov bp, 9
.zero_rows:
    inc di
    mov cl, 9
    rep stosb
    inc di
    dec bp
    jnz .zero_rows

    mov si, back_rank
    mov di, board + 23
    mov cl, 9
.top_back:
    lodsb
    or al, 0x80
    stosb
    loop .top_back

    mov si, back_rank
    mov di, board + 111
    mov cl, 9
    rep movsb

    mov bp, board
    mov byte [bp + 35], 135
    mov byte [bp + 41], 134
    mov byte [bp + 101], 6
    mov byte [bp + 107], 7

    mov al, 129
    mov di, board + 45
    mov cl, 9
    rep stosb
    mov al, 1
    mov di, board + 89
    mov cl, 9
    rep stosb

; XOR with side-to-move clears bit 7 for own pieces; AL then holds kind-1.
; SI/CX are the outer scan cursor/count; gen_piece preserves them.
generate_moves:
    mov di, moves
%ifdef TEST_MODE
    mov bp, board
    mov cx, 143
%else
    ; init_position ends with BP=board and CX=0.
    mov cl, 143
%endif
.scan:
    mov si, bp
    lodsb
%ifdef TEST_MODE
    xor al, [state + 14]
%else
    ; Black is fixed in the normal standard-start candidate; refresh SF from AL.
    or al, al
%endif
    js .scan_next
    call gen_piece
 .scan_next:
    inc bp
    loop .scan
    xchg ax, cx
    stosw
    ret

; BP = source square address; AL = piece-kind index (0..13).
; Preserve only SI/CX, the outer scan cursor/count. DI is the shared output cursor.
gen_piece:
    push cx

    ; AL already holds (piece kind - 1) from the validated board scan.
%ifdef TEST_MODE
    mov bx, piece_offsets
%else
    mov bx, piece_offsets - 1
%endif
    xlat
    cbw
    xchg ax, si
    lea si, [bx + si]

.direction:
    lodsb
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
    mov bx, bp
%ifdef TEST_MODE
    test byte [bx], 0x80
    jz .oriented
    neg ax
%endif
.oriented:
    xchg ax, dx
    add bx, dx

.ray:
    mov al, [bx]
%ifdef TEST_MODE
    cmp al, 0x0f
    je .next_direction
%endif
    test al, al
    jz .emit
    xor al, [bp]
    jns .next_direction

.emit:
    mov ax, bp
    mov ah, bl
    stosw

    ; SF is set for an enemy capture and clear for an empty square.
    js .next_direction
    add bx, dx
    loop .ray

.next_direction:
    jmp short .direction

.finished:
    pop cx
    ret

back_rank:
    db 2, 3, 4, 5, 8, 5, 4, 3, 2

; Each piece descriptor is a byte offset into a zero-terminated direction list.
; Direction bytes use signed 7-bit deltas; bit 7 marks a sliding ray.
; The value zero terminates a list. Promoted minors share the Gold list.
%ifdef TEST_MODE
piece_offsets:
    db 0
    db 15, 17, 19, 22, 30, 41, 50, 28, 30, 30, 30, 30, 37, 46

directions:
    db 0x75, 0                         ; Pawn: -11
%else
; Share the pawn list terminator with the empty-square offset entry.
pawn_direction:
    db 0x75, 0
piece_offsets:
    db 0xFE, 9, 11, 14, 22, 29, 34, 20

directions:
%endif
    db 0xF5, 0                         ; Lance: slide -11
    db 0x69, 0x6B, 0                  ; Knight: -23, -21
    db 0x74, 0x75, 0x76, 0x0A, 0x0C, 0 ; Silver
    ; King = two unique diagonal steps followed by Gold's six directions.
    db 0x0A, 0x0C
    db 0x74, 0x75, 0x76, 0x7F, 0x01, 0x0B, 0 ; Gold and promoted minors
%ifdef TEST_MODE
    ; Horse = four step directions followed by Bishop's four sliding directions.
    db 0x75, 0x7F, 0x01, 0x0B
    db 0xF4, 0xF6, 0x8A, 0x8C, 0
    ; Dragon = four step directions followed by Rook's four sliding directions.
    db 0x74, 0x76, 0x0A, 0x0C
    db 0xF5, 0xFF, 0x81, 0x8B, 0
%else
    ; Standard COM does not need promoted-piece prefixes.
    db 0xF4, 0xF6, 0x8A, 0x8C, 0
    db 0xF5, 0xFF, 0x81, 0x8B, 0
%endif

