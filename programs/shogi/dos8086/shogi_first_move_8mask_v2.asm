bits 16
cpu 8086
org 0x100

; 8-bit regular-direction masks with AL compare ordering with a separate two-step knight mask.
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
    xor dh,dh
    cmp al,3
    cbw
    xchg ax,si
    mov dl,[piece_masks+si]
    jne .regular
    mov dh,3
.regular:
    mov si,directions
    mov cl,10
.direction:
    shr dx,1
    lodsb
    jnc .loop
    mov bx,di
    add bl,al
    test byte [bx],0x80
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

; The low eight mask bits correspond to the eight adjacent directions.
; Piece 3 (knight) uses mask 0x0300, loaded by the cmp/mov dh sequence.
piece_masks:
    db 0,2,2,0,0xa7,0x5f,0xa5,0x5a,0xff

; Eight adjacent offsets followed by the two knight jumps.
directions:
    db 0xf5,0xf6,0xf7,0xff,0x01,0x09,0x0a,0x0b,0xeb,0xed
