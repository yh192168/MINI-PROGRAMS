bits 16
cpu 8086
org 0x100

; DOS COM pseudo-legal board move generator.
; 11x13 mailbox: rows 0,1,11,12 and columns 0,10 use 0x80 sentinels.
; Piece low nibble: 1..8 normal pieces, 9..12 promoted minors, 13 horse, 14 dragon.
; Bit 7 marks Black; XOR exposes side differences through the sign flag. Black advances toward smaller row numbers.
; 0x80 sentinels are negative for White and map to empty-kind zero for Black.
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
    mov al, 0x80
    mov cl, 158
    rep stosb                        ; board and state start as 0x80; CH=0 at DOS entry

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
    rep movsb

    mov si, back_rank
    mov di, board + 111
    mov cl, 9
.bottom_back:
    lodsb
    or al, 0x80
    stosb
    loop .bottom_back

    mov si, board
    mov byte [si + 35], 7
    mov byte [si + 41], 6
    mov byte [si + 101], 134
    mov byte [si + 107], 135

    mov al, 1
    mov di, board + 45
    mov cl, 9
    rep stosb
    mov al, 129
    mov di, board + 89
    mov cl, 9
    rep stosb

; XOR with side-to-move clears bit 7 for own pieces; AL then holds kind-1.
; SI/CX are the outer scan cursor/count; gen_piece preserves them.
; The final pawn-row REP leaves CX=0, so CL alone is sufficient here.
generate_moves:
    mov di, moves
    mov si, board
    mov cl, 143
.scan:
    mov bp, si
    lodsb
    xor al, [state + 14]
    jle .scan_next
    call gen_piece
.scan_next:
    loop .scan
    xchg ax, cx
    stosw
    ret

; BP = source square address; AL = piece-kind index (0..13).
; Preserve only SI/CX, the outer scan cursor/count. DI is the shared output cursor.
gen_piece:
    push cx
    push si

    ; AL already holds (piece kind - 1) from the validated board scan.
    mov bx, piece_offsets
    xlat
    cbw
    xchg ax, si
    add si, bx                         ; same pointer, shorter than LEA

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

    ; All movement lists are left/right symmetric. Negating vectors
    ; for White mirrors forward/backward and only swaps symmetric sides.
    mov bx, bp
    test byte [bx], 0x80
    jnz .oriented
    neg ax
.oriented:
    xchg ax, dx
    add bx, dx

.ray:
    mov al, [bx]
    cmp al, 0x80
    je .next_direction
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
    pop si
    pop cx
    ret

back_rank:
    db 2, 3, 4, 5, 8, 5, 4, 3, 2

; Each piece descriptor is a byte offset into a zero-terminated direction list.
; Direction bytes use signed 7-bit deltas; bit 7 marks a sliding ray.
; The value zero terminates a list. Promoted minors share the Gold list.
piece_offsets:
    db 0, 15, 17, 19, 22, 30, 41, 50, 28, 30, 30, 30, 30, 37, 46

directions:
    db 0x75, 0                         ; Pawn: -11
    db 0xF5, 0                         ; Lance: slide -11
    db 0x69, 0x6B, 0                  ; Knight: -23, -21
    db 0x74, 0x75, 0x76, 0x0A, 0x0C, 0 ; Silver
    ; King = two unique diagonal steps followed by Gold's six directions.
    db 0x0A, 0x0C
    db 0x74, 0x75, 0x76, 0x7F, 0x01, 0x0B, 0 ; Gold and promoted minors
    ; Horse = four step directions followed by Bishop's four sliding directions.
    db 0x75, 0x7F, 0x01, 0x0B
    db 0xF4, 0xF6, 0x8A, 0x8C, 0
    ; Dragon = four step directions followed by Rook's four sliding directions.
    db 0x74, 0x76, 0x0A, 0x0C
    db 0xF5, 0xFF, 0x81, 0x8B, 0

