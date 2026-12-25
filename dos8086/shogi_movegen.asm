bits 16
cpu 8086
org 0x100

; DOS COM pseudo-legal board move generator.
; 10x11 mailbox: one guard row above/below and one sentinel column per row.
; Piece low six bits are direction offsets+11: Gold also represents all promoted minors.
; Bit 7 marks Black; XOR exposes side differences through the sign flag. Black advances toward smaller row numbers.
; One guard row is sufficient for the Black standard-start position; the sentinel column blocks horizontal wrap.
; Full COM outputs destination bytes at board+100; TEST_MODE outputs move pairs at 1200h.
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
    mov cl, 100
    rep stosb                        ; initialize scanned mailbox rows only

    xor ax, ax
    mov di, board + 61
    mov cl, 29
    rep stosb                        ; clear rows 6..8 as one contiguous span
    mov al, 141
    mov di, board + 71
    mov cl, 9
    rep stosb                        ; Black pawn wall
    ; Keep the initial 0x80 sentinel at the blocked bishop square.
    mov byte [bp + 82], 0x80         ; retain the bishop's blocking square
    mov byte [bp + 88], 143          ; compact-code rook
    mov si, back_rank
    mov di, board + 91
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
    mov cl, 110
%else
    mov cl, 100
%endif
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
%ifdef TEST_MODE
    mov cl, 1
    jnc .step
%endif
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
    test al, al
    jz .emit
    xor al, [bp]
    jns .next_direction
%else
    test al, al
    jnz .next_direction
%endif

.emit:
%ifdef TEST_MODE
    mov ax, bp
    mov ah, bl
    stosw
    ; Stop after an enemy capture in the generic test engine.
    js .next_direction
%else
    mov al, bl
    stosb
%endif
    add bx, dx
    loop .ray

.next_direction:
    jmp short .direction

.finished:
    pop cx
    ret

back_rank:
    db 146, 128, 139, 139, 139, 139, 139, 128, 146

; Direction bytes encode (signed delta * 2) + slide flag in bit 0.
; Each piece code stores its list's byte offset from directions, plus 11.
%ifdef TEST_MODE
directions:
    ; Generic test image retains all movement types and their original offsets.
    db 0xD6, 0xDA, 0
    db 0xEA, 0xEE, 0xEC, 0x12, 0x16, 0
    db 0x12, 0x16
    db 0xEA, 0xEE, 0xFE, 0x02, 0x14, 0xEC, 0
    db 0xEC, 0xFE, 0x02, 0x14
    db 0xEB, 0xEF, 0x13, 0x17, 0
    db 0xEA, 0xEE, 0x12, 0x16
    db 0xFF, 0x03, 0x15, 0xED, 0
%else
directions:
    ; Major pieces share their three forward steps; Pawn uses the final step.
    db 0xEA, 0xEE, 0xEC, 0
    ; Rook uses only horizontal rays; the Pawn wall and Knights block vertical rays.
    db 0xFF, 0x03, 0
    ; Lance uses its own forward ray.
    db 0xED, 0
%endif

