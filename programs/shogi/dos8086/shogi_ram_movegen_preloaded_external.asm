bits 16
cpu 8086
org 0x100

; Shogi DOS COM callable payload: normalized sparse move generator with external direction data.
; Entry ABI: SI=1100h (piece list), DI=1200h (output), CH=0, DF=0;
; DS=SS=ES. The 10x13 mailbox is at DS:1000h.
; Own pieces are 1..14; opponents 81h..8Eh; empty=0; border=0Fh.
; White-to-move positions are vertically mirrored by the caller.
; Each list record is [source_address-1, direction_list_address], both words.
; A source word FFFFh terminates the list.
; Output is (from_index,to_index) byte pairs; DI returns one past the output.
; Direction lists are caller-supplied at DS:E000h (40 bytes).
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

