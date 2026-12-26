bits 16
cpu 8086
org 0x100

; Shogi DOS COM: predecoded sparse-list pseudo-legal move generator; CH=0 entry ABI.
; Normalized 10x13 mailbox at DS:1000h: own=1..14, opponent=81h..8Eh,
; empty=0, border=0Fh. White-to-move positions are vertically mirrored.
; DS:1100h contains records: [16-bit source address, 16-bit direction-list
; address], repeated and terminated by a zero source address word.
; Output at ES:1200h is (from_index,to_index) byte pairs, 0000h terminated.
; Preconditions: DS=SS=ES, DF=0 and CH=0 on entry.

piece_list equ 0x1100
moves      equ 0x1200

start:
    mov di, moves
    mov si, piece_list
.scan:
    lodsw
    or ax, ax
    jz .done
    xchg ax, bp
    lodsw
    push si
    xchg ax, si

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

; Direction list data. The caller points each sparse-list record at the
; correct sequence here; all movement bytes remain inside this COM image.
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
