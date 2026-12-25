bits 16
cpu 8086
org 0x100

; DOS COM pseudo-legal board move generator.
; 11x13 mailbox: rows 0,1,11,12 and columns 0,10 use 0x80 sentinels.
; Piece low six bits are direction offsets+11: Gold also represents all promoted minors.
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
init_position:
%endif

; Standard start position. Board/state are runtime RAM, not COM file data.
    mov di, board
    mov al, 0x7f
    mov cl, 143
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
    push si
    rep movsb
    pop si

    mov di, board + 111
    mov cl, 9
.bottom_back:
    lodsb
    or al, 0x80
    stosb
    loop .bottom_back

    mov bp, board
    mov byte [bp + 35], 42
    mov byte [bp + 41], 33
    mov byte [bp + 101], 161
    mov byte [bp + 107], 170

    mov al, 27
    mov di, board + 45
    mov cl, 9
    rep stosb
    mov al, 155
    mov di, board + 89
    mov cl, 9
    rep stosb

; XOR with side-to-move clears bit 7 for own pieces; AL then holds direction offset+11.
; BP/CX are the outer scan cursor/count; gen_piece preserves BP and CX.
; The final pawn-row REP leaves CX=0, so CL alone is sufficient here.
generate_moves:
%ifdef TEST_MODE
    mov bp, board
    xor ah, ah
%endif
    mov di, moves
    mov cl, 143
.scan:
    mov al, [bp]
%ifdef TEST_MODE
    xor al, [state + 14]
    jle .scan_next
%else
    jns .scan_next
%endif
    call gen_piece
.scan_next:
    inc bp
    loop .scan
%ifdef TEST_MODE
    xchg ax, cx
%endif
    stosw
    ret

; BP = source square address; AL = piece-kind index (0..13).
; BP remains the source-square address; CX is the shared outer/ray counter.
gen_piece:
    push cx

    ; AL already holds (piece kind - 1) from the validated board scan.
%ifdef TEST_MODE
    mov si, directions - 11
%else
    mov si, directions - 139
%endif
    add si, ax

.direction:
    lodsb
    sar al, 1
    cbw
    jz .finished
    mov cl, 1
    jnc .step
    mov cl, 9
.step:

    ; All movement lists are left/right symmetric. Negating vectors
    ; for White mirrors forward/backward and only swaps symmetric sides.
    mov bx, bp
%ifdef TEST_MODE
    test byte [bx], 0x80
    jnz .oriented
    neg ax
%endif
.oriented:
    xchg ax, dx
    add bx, dx

.ray:
    mov al, [bx]
%ifdef TEST_MODE
    cmp al, 0x80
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
    db 45, 11, 14, 22, 20, 22, 14, 11, 45

; Direction bytes encode (signed delta * 2) + slide flag in bit 0.
; Each piece code stores its list's byte offset from directions, plus 11.
directions:
    ; Knight and Silver retain their independent step lists.
    db 0xD2, 0xD6, 0
    db 0xE8, 0xEA, 0xEC, 0x14, 0x18, 0
    ; King uses a two-direction prefix followed by Gold's six directions.
    db 0x14, 0x18
    ; Gold ends in the Pawn's forward step, so Pawn can point into this list.
    db 0xE8, 0xEC, 0xFE, 0x02, 0x16, 0xEA, 0
    ; Horse = four step directions followed by Bishop's sliding directions.
    db 0xEA, 0xFE, 0x02, 0x16
    db 0xE9, 0xED, 0x15, 0x19, 0
    ; Dragon = four step directions followed by Rook's sliding directions.
    db 0xE8, 0xEC, 0x14, 0x18
    ; Rook ends in Lance's forward ray.
    db 0xFF, 0x03, 0x17, 0xEB, 0

