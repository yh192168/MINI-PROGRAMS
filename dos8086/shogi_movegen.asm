bits 16
cpu 8086
org 0x100

; DOS COM pseudo-legal move generator specialized for Black's standard initial position.
; Full build uses a 10-column mailbox with one right-edge sentinel per row.
; Test build uses the complete 11x13 mailbox for arbitrary positions.
; Test-mode piece codes use offsets+11; full Black-start codes are direct direction offsets.
; Bit 7 marks Black; full build always generates Black moves. Sentinel code 3 selects the shared zero terminator.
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
    mov al, 0x83
%endif
    mov cl, 40
    rep stosb

    xor ax, ax
    mov di, bp
    mov cl, 10
    rep stosb

%ifdef TEST_MODE
    mov al, 144
%else
    mov al, 130
%endif
    mov cl, 9
    rep stosb

%ifdef TEST_MODE
    inc di
    xor al, al
    mov cl, 9
    rep stosb

    mov si, back_rank
    inc di
    mov cl, 9
    rep movsb
    mov byte [bp + 24], 150
    mov byte [bp + 30], 159
%else
    inc di
    mov si, back_rows
    mov cl, 19
    rep movsb
%endif

; XOR with side-to-move clears bit 7 for own pieces; AL then holds direction offset+11.
; BP is the scan/source pointer; the final pawn-row REP leaves CX=0.
generate_moves:
%ifdef TEST_MODE
    mov bp, board
    mov si, directions - 22
    xor ah, ah
    mov di, moves
    mov cl, 143
%else
    mov cl, 39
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

%ifdef TEST_MODE
back_rank:
    db 162, 128, 131, 139, 137, 139, 131, 128, 162
%else
back_rows:
    db 0, 131, 0, 0, 0, 0, 0, 132, 0, 0x83
    db 130, 131, 128, 128, 128, 128, 128, 131, 130
%endif

; Direction tables: generic for TEST_MODE; specialized for the Black start position otherwise.
%ifdef TEST_MODE
    db 0xD2, 0xD6, 0
    db 0xE8, 0xEA, 0xEC, 0x14, 0x18, 0
    db 0x14, 0x18

directions:
    db 0xE8, 0xEC, 0xFE, 0x02, 0x16, 0xEA, 0
    db 0xEA, 0xFE, 0x02, 0x16
    db 0xE9, 0xED, 0x15, 0x19, 0
    db 0xE8, 0xEC, 0x14, 0x18
    db 0xFF, 0x03, 0x17, 0xEB, 0
%else
directions:
    db 0xEA, 0xEE, 0xEC, 0
    db 0xFF, 0x03, 0
%endif

