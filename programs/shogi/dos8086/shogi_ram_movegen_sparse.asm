bits 16
cpu 8086
org 0x100

; Shogi DOS COM: normalized sparse-list RAM-input pseudo-legal generator.
; The caller supplies a normalized 10x13 mailbox at DS:1000h.
; Own pieces are 1..14; opponents are 81h..8Eh; empty=0; border=0Fh.
; White-to-move boards are vertically mirrored before entry.
; DS:1100h contains 16-bit offsets of own pieces, terminated by 0000h.
; Output at ES:1200h is (from_index,to_index) byte pairs, 0000h terminated.
; Preconditions: DS=SS=ES and DF=0.

piece_list equ 0x1100
moves      equ 0x1200

start:
    mov di, moves
    mov si, piece_list
    xor cx, cx
.scan:
    lodsw
    or ax, ax
    jz .done
    push si
    xchg ax, bp
    mov al, [bp]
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
    pop si
    jmp short .scan

.done:
    stosw
    ret

; Direction bytes: signed 7-bit mailbox delta; bit 7 marks a sliding ray.
; Promoted minors reuse the Gold movement list.
piece_offsets:
    db 0
    db 16, 18, 20, 23, 31, 42, 51, 29, 31, 31, 31, 31, 38, 47
    db 0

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
