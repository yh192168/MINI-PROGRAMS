bits 16
cpu 8086
org 0x100

; 80-byte-track DI-return addressing experiment: return one Black pseudo-legal adjacent move.
; Caller supplies a 10x13 mailbox at 1001h with a guard at 1000h.
; 00 = sentinel, 80h = empty, 01..08 = Black, 81h..88h = White.
; Sliders are one-step only. No promotion, hands, drops or king-safety test.
; On success returns DI=source address, BX=target address, CF=0.
; No move returns CF=1.

board equ 0x1001

start:
    cld
    mov di,board
    mov cx,130
.scan:
    mov al,[di]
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
    lodsb
    jnc .loop
    mov bx,di
    add bl,al
    mov al,[bx]
    or al,al
    js .emit
.loop:
    loop .direction
    pop cx
.next:
    inc di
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
    dw 0x017c
    dw 0x0294
    dw 0x0168
    dw 0x03fc

directions:
    db 0xeb,0xed,0xf5,0xf6,0xf7,0xff,0x01,0x09,0x0a,0x0b
