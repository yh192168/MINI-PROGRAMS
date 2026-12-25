bits 16
cpu 8086
org 0x100

; DOS COM pseudo-legal move generator specialized for Black's standard initial position.
; Full build keeps only four relevant playable rows, plus a bottom sentinel row.
; Test build uses the complete 11x13 mailbox for arbitrary positions.
; Test-mode piece codes use offsets+11; full Black-start codes are direct direction offsets.
; Bit 7 marks Black; full build always generates Black moves. Full sentinel 0x85 selects a zero-length direction list. Immobile Knights and Lances use it as a blocker.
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
    mov bp, di
%ifdef TEST_MODE
    mov al, 0x82
%else
    mov al, 0x85
%endif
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
    inc di
    inc di
    mov cl, 9
    rep movsb

%ifdef TEST_MODE
    mov byte [bp + 24], 150
    mov byte [bp + 30], 159
%else
    mov byte [bp + 24], 147
    mov byte [bp + 30], 156
%endif

%ifdef TEST_MODE
    mov al, 144
%else
    mov al, 141
%endif
    mov di, board + 12
    mov cl, 9
    rep stosb

; XOR with side-to-move clears bit 7 for own pieces; AL then holds direction offset+11.
; BP is the scan/source pointer; the final pawn-row REP leaves CX=0.
generate_moves:
%ifdef TEST_MODE
    mov bp, board
    mov si, directions - 22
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
%ifdef TEST_MODE
    jle .scan_next
%else
    js .scan_next
%endif
.piece:
    push cx
    push si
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
%endif
    add bx, dx
    loop .ray

.next_direction:
    jmp short .direction

.finished:
    pop si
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
%ifdef TEST_MODE
    db 162, 128, 131, 139, 137, 139, 131, 128, 162
%else
    ; Starting Knights and Lances never move; sentinel code 5 keeps them as blockers.
    db 133, 133, 128, 136, 134, 136, 128, 133, 133
%endif

; SI points here after copying back_rank. Test build retains the Knight list;
; the Black-start binary omits it and begins with Silver at offset zero.
%ifdef TEST_MODE
    db 0xD2, 0xD6, 0
%endif
    db 0xE8, 0xEA, 0xEC, 0x14, 0x18, 0
    db 0x14, 0x18

; Direction bytes encode (signed delta * 2) + slide flag in bit 0.
; Each piece code stores its list's byte offset from directions, plus 11.
directions:
    ; Gold ends in the Pawn's forward step, so Pawn can point into this list.
    db 0xE8, 0xEC, 0xFE, 0x02, 0x16, 0xEA, 0
    ; Horse = four step directions followed by Bishop's sliding directions.
    db 0xEA, 0xFE, 0x02, 0x16
    db 0xE9, 0xED, 0x15, 0x19, 0
    ; Dragon = four step directions followed by Rook's sliding directions.
    db 0xE8, 0xEC, 0x14, 0x18
    ; Rook ends in Lance's forward ray.
    db 0xFF, 0x03, 0x17, 0xEB, 0

