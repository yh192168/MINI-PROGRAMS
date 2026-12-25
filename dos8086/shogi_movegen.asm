bits 16
cpu 8086
org 0x100

; DOS COM pseudo-legal move generator specialized for Black's standard initial position.
; Full build keeps only four relevant playable rows, plus a bottom sentinel row.
; Test build uses the complete 11x13 mailbox for arbitrary positions.
; Piece low six bits are direction offsets+11; promoted minors share Gold's movement code.
; Bit 7 marks Black; full build always generates Black moves.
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
    mov al, 0x80
    mov cl, 55
    rep stosb

    xor ax, ax
    mov di, board + 1
    mov cl, 9
    rep stosb
    mov di, board + 23
    mov cl, 9
    rep stosb

    mov si, back_rank
    mov di, board + 34
    mov cl, 9
    rep movsb

    mov bp, board
    mov byte [bp + 24], 161
    mov byte [bp + 30], 170

    mov al, 155
    mov di, board + 12
    mov cl, 9
    rep stosb

; XOR with side-to-move clears bit 7 for own pieces; AL then holds direction offset+11.
; BP is the scan/source pointer; the final pawn-row REP leaves CX=0.
generate_moves:
%ifdef TEST_MODE
    mov bp, board
    xor ah, ah
%endif
    mov di, moves
%ifdef TEST_MODE
    mov cl, 143
%else
    mov cl, 55
%endif
.scan:
    mov al, [bp]
%ifdef TEST_MODE
    xor al, [state + 14]
%else
    xor al, 0x80
%endif
    jle .scan_next
.piece:
    push cx

    ; AL already holds (piece kind - 1) from the validated board scan.
    mov si, directions - 11
    add si, ax

.direction:
    lodsb
    sar al, 1
    cbw
    jz .finished
    sbb cx, cx
    inc cx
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
    test al, al
    jz .emit
    xor al, [bp]
    jns .next_direction
%else
    or al, al
    js .next_direction
%endif

.emit:
    mov ax, bp
    mov ah, bl
    stosw

%ifdef TEST_MODE
    js .next_direction
%else
    jnz .next_direction
%endif
    add bx, dx
    loop .ray

.next_direction:
    jmp short .direction

.finished:
    pop cx
.scan_next:
    inc bp
    loop .scan
%ifdef TEST_MODE
    xchg ax, cx
%endif
    stosw
    ret

back_rank:
    db 173, 139, 142, 150, 148, 150, 142, 139, 173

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

