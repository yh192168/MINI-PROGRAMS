bits 16
cpu 8086
org 0x100

; Single-source callable selector.
; Caller ABI: DS=board/tables, BX=piece_masks, SI=directions,
; DI=selected Black source square, AL=compact piece class,
; CX=10, DF=0.
; Classes: Knight=0, Pawn/Lance=1, Silver=2, Gold=3,
; Bishop=4, Rook=5, King=6; empty/White=80h, sentinel=FFh.
; On success BX=target, DI=source, CF=0. No candidate: CF=1.
; This does not scan for a source piece or initialize caller state.

    or al,al
    cbw
    xlat
    xchg ax,dx
    jnz .regular
    mov dh,3
.regular:
.direction:
    shr dx,1
    lodsb
    jnc .loop
    mov bx,di
    add bl,al
    cmp byte [bx],0x80
    je .found
.loop:
    loop .direction
    stc
    ret
.found:
    ret

piece_masks:
    db 0,2,0xa7,0x5f,0xa5,0x5a,0xff

directions:
    db 0xf5,0xf6,0xf7,0xff,0x01,0x09,0x0a,0x0b,0xeb,0xed
