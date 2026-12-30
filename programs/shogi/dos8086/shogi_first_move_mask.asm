bits 16
cpu 8086
org 0x100

; sub-91-byte mask-table experiment: return one Black pseudo-legal adjacent move.
; Caller supplies a 10x13 mailbox at 1001h with a guard at 1000h.
; 00 = sentinel, 80h = empty, 01..08 = Black, 81h..88h = White.
; Sliders are one-step only. No promotion, hands, drops or king-safety test.
; On success returns BP=source address, BX=target address, CF=0.
; No move returns CF=1.

board equ 0x1001

start:
    cld
    mov bp,board
    mov cx,130
.scan:
    mov al,[bp]
    or al,al
    js .next
    push cx
    cbw
    xchg ax,si
    shl si,1
    mov dx,[piece_masks+si]
    mov si,directions
    mov cl,10
.direction:
    shr dx,1
    jnc .skip
    lodsb
    mov bx,bp
    add bl,al
    mov al,[bx]
    or al,al
    js .emit
    jmp short .loop
.skip:
    inc si
.loop:
    loop .direction
    pop cx
.next:
    inc bp
    loop .scan
    stc
    ret
.emit:
    pop cx
    ret

; Bit 0..9 correspond to the ten signed mailbox deltas below.
; The low bit is consumed first by SHR DX,1.
piece_masks:
    dw 0x0000
    dw 0x0008
    dw 0x0008
    dw 0x0003
    dw 0x029c
    dw 0x039c
    dw 0x0294
    dw 0x0168
    dw 0x03fc

directions:
    db 0xeb,0xed,0xf5,0xf6,0xf7,0xff,0x01,0x09,0x0a,0x0b
