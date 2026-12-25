bits 16
cpu 8086
org 0x100

; RAM-input DOS COM pseudo-legal move generator.
; Input:
;   0x1000..0x1081 : 10x13 mailbox board (130 bytes)
;   0x1090         : side to move (0=Black, 0x80=White)
; Output:
;   0x1200..       : (from_index,to_index) byte pairs, terminated by 00 00
; Workspace and I/O buffers are supplied by the caller; they are not in the COM image.
board       equ 0x1000
state       equ board + 130
moves       equ 0x1200

start:
    cld
    mov bp, board
    mov di, moves
    mov cx, 130

.scan:
    mov si, bp
    lodsb
    cmp al, 0x0f
    je .scan_next
    xor al, [state + 14]
    js .scan_next
    call gen_piece

.scan_next:
    inc bp
    loop .scan

    xchg ax, cx
    stosw
    ret

; BP = source square address; AL is piece kind with the side bit removed.
; Preserve CX, the outer board-scan counter.
gen_piece:
    push cx
    mov bx, piece_offsets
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
    mov bx, bp
    test byte [bx], 0x80
    jz .oriented
    neg ax
.oriented:
    xchg ax, dx
    add bx, dx

.ray:
    mov al, [bx]
    cmp al, 0x0f
    je .next_direction
    test al, al
    jz .emit
    xor al, [bp]
    jns .next_direction

.emit:
    mov ax, bp
    mov ah, bl
    stosw
    js .next_direction
    add bx, dx
    loop .ray

.next_direction:
    jmp short .direction

.finished:
    pop cx
    ret

; Direction bytes: signed 7-bit mailbox delta; bit 7 marks a sliding ray.
; Piece numbers 9..12 (promoted minors) reuse the Gold movement list.
piece_offsets:
    db 0
    db 15, 17, 19, 22, 30, 41, 50, 28, 30, 30, 30, 30, 37, 46

directions:
    db 0x76, 0
    db 0xF6, 0
    db 0x6B, 0x6D, 0
    db 0x75, 0x76, 0x77, 0x09, 0x0B, 0
    db 0x09, 0x0B
    db 0x75, 0x76, 0x77, 0x7F, 0x01, 0x0A, 0
    db 0x76, 0x7F, 0x01, 0x0A
    db 0xF5, 0xF7, 0x89, 0x8B, 0
    db 0x75, 0x77, 0x09, 0x0B
    db 0xF6, 0xFF, 0x81, 0x8A, 0
