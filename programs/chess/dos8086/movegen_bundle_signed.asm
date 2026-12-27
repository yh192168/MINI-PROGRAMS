bits 16
cpu 8086
org 100h

; 96-byte signed-board pseudo-legal move-generation bundle.
; Code: 15-byte leaper + 28-byte ray + 34-byte pawn = 77 bytes.
; Tables: 8-byte knight + 8-byte king/slider + 3-byte pawn = 19 bytes.
;
; Common input:
;   BP = source square, 0x88 mailbox format
;   BX = 1000h (256-byte signed-piece board base; BH=10h)
;   DI = destination byte-buffer offset
;   DS = ES; DF = 0
;   DS:1000h = 256-byte board:
;     0 = empty
;     negative piece ID (-1..-6) = moving side's pieces
;     positive piece ID (+1..+6) = opponent pieces
;     80h = sentinel in every invalid 0x88 cell and offsets 80h..FFh
;
; Entry points / extra inputs:
;   leaper (offset 0): SI=knight_dirs or king_dirs; CX=8.
;   ray (offset 15): SI=slider_dirs; CX=4 bishop, SI+4/CX=4 rook,
;                    SI=slider_dirs/CX=8 queen.
;   pawn (offset 43): SI=pawn_dirs; CX=3; DH=+1 white or -1 black.
;
; Output: pseudo-legal destination 0x88 bytes at ES:DI; DI advances.
; The board stores piece identity and relative ownership in one byte.
; King safety, check, pins, castling, pawn double-step, promotion, and
; en passant are outside this component. Not a standalone game.

leaper:
.leaper_loop:
    lodsb
    cbw
    add ax,bp
    mov bl,al
    test byte [bx],80h
    js .leaper_next
    stosb
.leaper_next:
    loop .leaper_loop
    ret

ray:
.ray_direction:
    lodsb
    cbw
    mov dx,ax
    mov ax,bp
    add ax,dx
.ray_step:
    mov bl,al
    test byte [bx],80h
    js .ray_next
    stosb
    cmp byte [bx],0
    jne .ray_next
    add ax,dx
    jmp .ray_step
.ray_next:
    loop .ray_direction
    ret

pawn:
.pawn_direction:
    lodsb
    cbw
    imul dh
    add ax,bp
    mov bl,al
    test byte [bx],80h
    js .pawn_next
    cmp cx,3
    jne .pawn_capture
    cmp byte [bx],0
    jne .pawn_next
    jmp .pawn_emit
.pawn_capture:
    cmp byte [bx],0
    je .pawn_next
.pawn_emit:
    stosb
.pawn_next:
    loop .pawn_direction
    ret

knight_dirs:
    db -33,-31,-18,-14,14,18,31,33
slider_dirs:
    db -17,-15,15,17,-16,-1,1,16
pawn_dirs:
    db 16,15,17
