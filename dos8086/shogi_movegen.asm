bits 16
cpu 8086
org 0x100

; DOS COM pseudo-legal move generator specialized for Black's standard initial position.
; Full build keeps only four relevant playable rows, plus a bottom sentinel row.
; Test build uses the complete 11x13 mailbox for arbitrary positions.
; Test-mode uses relative offsets; full Black-start bytes hold absolute direction-list addresses.
; Full build is Black-only: nonzero board bytes are pieces or no-op sentinels; zero bytes are empty squares.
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
    mov al, ((empty_list - $$ + 0x100) & 0xff)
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

    mov byte [bp + 24], ((bishop_list - $$ + 0x100) & 0xff)
    mov byte [bp + 30], ((rook_list - $$ + 0x100) & 0xff)

    mov al, ((pawn_list - $$ + 0x100) & 0xff)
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
    or al, al
    jz .scan_next
%endif
.piece:
%ifdef TEST_MODE
    push cx
    push si
    add si, ax
%else
    push cx
    inc ah
    xchg ax, si
%endif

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
    jnz .next_direction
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
%ifdef TEST_MODE
    pop si
%endif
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
    db ((lance_list - $$ + 0x100) & 0xff), ((knight_list - $$ + 0x100) & 0xff), ((silver_list - $$ + 0x100) & 0xff)
    db ((gold_list - $$ + 0x100) & 0xff), ((king_list - $$ + 0x100) & 0xff), ((gold_list - $$ + 0x100) & 0xff)
    db ((silver_list - $$ + 0x100) & 0xff), ((knight_list - $$ + 0x100) & 0xff), ((lance_list - $$ + 0x100) & 0xff)

; A list of absolute direction addresses fits in one byte within the COM segment.
knight_list:
    db 0xD2, 0xD6
empty_list:
    db 0
silver_list:
    db 0xE8, 0xEA, 0xEC, 0x14, 0x18, 0
king_list:
    db 0x14, 0x18
directions:
gold_list:
    db 0xE8, 0xEC, 0xFE, 0x02, 0x16, 0xEA, 0
pawn_list equ gold_list + 5
; Horse = four step directions followed by Bishop's sliding directions.
horse_list:
    db 0xEA, 0xFE, 0x02, 0x16
bishop_list:
    db 0xE9, 0xED, 0x15, 0x19, 0
; Dragon = four step directions followed by Rook's sliding directions.
dragon_list:
    db 0xE8, 0xEC, 0x14, 0x18
rook_list:
    db 0xFF, 0x03, 0x17, 0xEB, 0
lance_list equ rook_list + 3

