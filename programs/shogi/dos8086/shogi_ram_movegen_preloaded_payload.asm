bits 16
cpu 8086
org 0x100

; Shogi DOS COM callable payload: normalized, predecoded sparse move generator.
; Entry ABI: SI=1100h (piece list), DI=1200h (output), CH=0, DF=0;
; DS=SS=ES. The 10x13 mailbox is at DS:1000h.
; Own pieces are 1..14; opponents 81h..8Eh; empty=0; border=0Fh.
; White-to-move positions are vertically mirrored by the caller.
; Each list record is [source_address-1, direction_list_address], both words.
; A source word FFFFh terminates the list.
; Output is (from_index,to_index) byte pairs; DI returns one past the output.
; The caller provides the return address on the stack.

piece_list equ 0x1100
moves      equ 0x1200

.scan:
    lodsw
    inc ax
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
    ret

; Embedded direction descriptors. The caller passes pointers to these lists.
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
