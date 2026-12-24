bits 16
cpu 8086
org 0x100

; DOS COM pseudo-legal board move generator.
; 10x13 mailbox: rows 0,1,11,12 and column 9 are 0x0f sentinels.
; Piece low nibble: 1..8 normal pieces, 9..12 promoted minors, 13 horse, 14 dragon.
; Bit 7 marks White; XOR exposes side differences through the sign flag. Black advances toward smaller row numbers.
; Output: (from_index,to_index) byte pairs at 1200h, terminated by (0,0).
board       equ 0x1000
state       equ board + 130
moves       equ 0x1200

%ifdef TEST_MODE
start:
    ; Contract: DOS startup enters with DF=0; omitting CLD saves one byte.
    jmp generate_moves
%else
start:
    ; Fall through directly into init_position; the jump would target the next instruction.
%endif

; Standard start position. Board/state are runtime RAM, not COM file data.
init_position:
    mov di, board
    mov al, 0x0f
    mov cl, 130
    rep stosb

    xor ax, ax
    mov di, board + 20
    mov bp, 9
.zero_rows:
    mov cl, 9
    rep stosb
    inc di
    dec bp
    jnz .zero_rows

    mov si, back_rank
    mov di, board + 20
    mov cl, 9
.top_back:
    lodsb
    or al, 0x80
    stosb
    loop .top_back

    mov si, back_rank
    mov di, board + 100
    mov cl, 9
    rep movsb

    mov bp, board
    mov byte [bp + 31], 135
    mov byte [bp + 37], 134
    mov byte [bp + 91], 6
    mov byte [bp + 97], 7

    mov al, 129
    mov di, board + 40
    mov cl, 9
    rep stosb
    mov al, 1
    mov di, board + 80
    mov cl, 9
    rep stosb

; XOR with side-to-move clears bit 7 for own pieces; AL then holds kind-1.
; SI/CX are the outer scan cursor/count; gen_piece preserves them.
generate_moves:
    mov di, moves
%ifdef TEST_MODE
    mov bp, board
    mov cx, 130
%else
    ; init_position ends with BP=board and CX=0.
    mov cl, 130
%endif
.scan:
    mov si, bp
    lodsb
%ifdef TEST_MODE
    cmp al, 0x0f
    je .scan_next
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
%ifdef TEST_MODE
    xchg ax, cx
    stosw
%endif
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
    db 0x76, 0                         ; Pawn: -10
    db 0xF6, 0                         ; Lance: slide -10
    db 0x6B, 0x6D, 0                  ; Knight: -21, -19
    db 0x75, 0x76, 0x77, 0x09, 0x0B, 0 ; Silver
    db 0x09, 0x0B                      ; King-only extra diagonals
    db 0x75, 0x76, 0x77, 0x7F, 0x01, 0x0A, 0 ; Gold and promoted minors
    db 0x76, 0x7F, 0x01, 0x0A
    db 0xF5, 0xF7, 0x89, 0x8B, 0
    db 0x75, 0x77, 0x09, 0x0B
    db 0xF6, 0xFF, 0x81, 0x8A, 0
%else
; Empty squares and 0x0f mailbox sentinels both resolve to a zero terminator.
pawn_direction:
    db 0x76, 0
piece_offsets:
    db 0xFF, 14, 16, 19, 27, 9, 34, 25

directions:
    ; Bishop list occupies offsets 9..13, placing the Lance terminator at offset 15.
    db 0xF5, 0xF7, 0x89, 0x8B, 0
    db 0xF6, 0                         ; Lance
    db 0x6B, 0x6D, 0                  ; Knight
    db 0x75, 0x76, 0x77, 0x09, 0x0B, 0 ; Silver
    db 0x09, 0x0B                      ; King-only extra diagonals
    db 0x75, 0x76, 0x77, 0x7F, 0x01, 0x0A, 0 ; Gold
    db 0xF6, 0xFF, 0x81, 0x8A, 0      ; Rook
%endif
