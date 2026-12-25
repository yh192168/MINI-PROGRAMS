bits 16
cpu 8086
org 0x100

; DOS COM pseudo-legal board move generator.
; 10x11 mailbox: one guard row above/below and one sentinel column per row.
; Piece low six bits are direction offsets+11: Gold also represents all promoted minors.
; Bit 7 marks Black; XOR exposes side differences through the sign flag. Black advances toward smaller row numbers.
; One guard row is sufficient for the Black standard-start position; the sentinel column blocks horizontal wrap.
; Full COM overlays output at board+20; TEST_MODE writes at 1200h; DI is the end pointer.
board       equ 0x1000
state       equ board + 110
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
    mov bp, board
    mov di, bp
    mov al, 0x80
    mov cl, 110
    rep stosb                        ; board and state start as 0x80; CH=0 at DOS entry

    xor ax, ax
    mov di, board + 10
    mov dx, 9
.zero_rows:
    inc di
    mov cl, 9
    rep stosb
    dec dx
    jnz .zero_rows
    mov si, back_rank
    push si
    mov di, board + 91
    mov cl, 9
.bottom_back:
    lodsb
    or al, 0x80
    stosb
    loop .bottom_back

    mov byte [bp + 22], 42
    mov byte [bp + 28], 33
    mov byte [bp + 82], 161
    mov byte [bp + 88], 170

    mov al, 27
    mov di, board + 31
    mov cl, 9
    rep stosb
    mov al, 155
    mov di, board + 71
    mov cl, 9
    rep stosb

    pop si
    mov di, board + 11
    mov cl, 9
    rep movsb

; XOR with side-to-move clears bit 7 for own pieces; AL then holds direction offset+11.
; BP/CX are the outer scan cursor/count; gen_piece preserves BP and CX.
; The final pawn-row REP leaves CX=0, so CL alone is sufficient here.
generate_moves:
%ifdef TEST_MODE
    mov bp, board
    xor ah, ah
    mov di, moves
%endif
    mov cl, 110
.scan:
    mov al, [bp]
%ifdef TEST_MODE
    xor al, [state + 14]
%else
    xor al, 0x80
%endif
    jle .scan_next
    call gen_piece
.scan_next:
    inc bp
    loop .scan
    ret

; BP = source square address; AL = piece-kind index (0..13).
; BP remains the source-square address; CX is the shared outer/ray counter.
gen_piece:
    push cx

    ; AL already holds (piece kind - 1) from the validated board scan.
    mov si, directions - 11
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
    db 0xD6, 0xDA, 0
    db 0xEA, 0xEC, 0xEE, 0x12, 0x16, 0
    ; King uses a two-direction prefix followed by Gold's six directions.
    db 0x12, 0x16
    ; Gold ends in the Pawn's forward step, so Pawn can point into this list.
    db 0xEA, 0xEE, 0xFE, 0x02, 0x14, 0xEC, 0
    ; Horse = four step directions followed by Bishop's sliding directions.
    db 0xEC, 0xFE, 0x02, 0x14
    db 0xEB, 0xEF, 0x13, 0x17, 0
    ; Dragon = four step directions followed by Rook's sliding directions.
    db 0xEA, 0xEE, 0x12, 0x16
    ; Rook ends in Lance's forward ray.
    db 0xFF, 0x03, 0x15, 0xED, 0

