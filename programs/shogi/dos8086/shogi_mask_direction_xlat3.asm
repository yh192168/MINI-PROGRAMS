bits 16
cpu 8086
org 0x100

; Generic one-source directional selector.
; Caller ABI: DS=board/directions, SI=10-byte direction table,
; DI=source square, DX=10-bit direction mask, CX=10, DF=0.
; Board: 80h=empty or White-occupied, FFh=sentinel.
; On success BX=target and CX>0; no target => CX=0. CF is unspecified.
; Piece-to-mask translation is caller work and is NOT included.
; Every direction is one-step only; sliders are not ray-traced.

.direction:
    shr dx,1
    lodsb
    jnc .loop
    mov bx,di
    add bl,al
    cmp byte [bx],0x80
    je .done
.loop:
    loop .direction
    ; CX is zero when all ten directions were exhausted.
.done:
    ret

directions:
    db 0xf5,0xf6,0xf7,0xff,0x01,0x09,0x0a,0x0b,0xeb,0xed
