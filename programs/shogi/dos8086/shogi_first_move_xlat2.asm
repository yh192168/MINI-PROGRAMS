bits 16
cpu 8086
org 0x100

; Ultra-compact caller ABI:
;   BX = piece_masks-1 (XLAT table base), BP = directions base
;   DI = 10x13 mailbox start, CX = 130, DF = 0
; Piece classes: Pawn/Lance=1, Knight=2, Silver=3, Gold=4,
; Bishop=5, Rook=6, King=7; 80h=empty, 00h=sentinel.
; On success: DI=target address, BX=source address, CF=0.
; No move: CF=1. One-step pseudo-legal only; sliders are not ray-traced.

.scan:
    mov al,[di]
    or al,al
    jle .next
    push cx
    cmp al,2
    cbw
    xlat
    xchg ax,dx
    jne .regular
    mov dh,3
.regular:
    push bp
    pop si
    mov cl,10
.direction:
    shr dx,1
    lodsb
    jnc .loop
    push di
    cbw
    add di,ax
    test byte [di],0x80
    js .emit
    pop di
.loop:
    loop .direction
    pop cx
.next:
    inc di
    loop .scan
    stc
    ret
.emit:
    pop bx
    pop cx
    ret

; Indexed by compact piece class in AL; BX is one byte before this table.
; Zero/sentinel is skipped by JLE, so no dummy index-zero mask is needed.
piece_masks:
    db 2,0,0xa7,0x5f,0xa5,0x5a,0xff

; Eight adjacent offsets, then the two Knight jumps.
directions:
    db 0xf5,0xf6,0xf7,0xff,0x01,0x09,0x0a,0x0b,0xeb,0xed
