bits 16
org 0x100

; 9x9 Shogi position in an 11x13 mailbox. This is an initializer probe,
; not a playable engine. The 143-byte board and 15-byte state live in RAM
; at 0200h and are not stored in the COM file.
board equ 0x0200
state equ board + 143

start:
    cld
    mov di, board
    mov al, 0xff
    mov cx, 143
    rep stosb

    xor ax, ax
    mov di, board + 22
    mov bp, 9
.zero_rows:
    inc di
    mov cx, 9
    rep stosb
    inc di
    dec bp
    jnz .zero_rows

    mov si, back_rank
    mov di, board + 23
    mov cx, 9
.top_back:
    lodsb
    or al, 16
    stosb
    loop .top_back

    mov si, back_rank
    mov di, board + 111
    mov cx, 9
    rep movsb

    mov byte [board + 35], 23
    mov byte [board + 41], 22
    mov byte [board + 101], 6
    mov byte [board + 107], 7

    mov al, 17
    mov di, board + 45
    mov cx, 9
    rep stosb
    mov al, 1
    mov di, board + 89
    mov cx, 9
    rep stosb

    xor ax, ax
    mov di, state
    mov cx, 15
    rep stosb
    ret

back_rank:
    db 2, 3, 4, 5, 8, 5, 4, 3, 2
