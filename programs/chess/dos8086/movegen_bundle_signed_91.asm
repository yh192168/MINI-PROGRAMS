bits 16
cpu 8086
org 100h

; 91-byte signed-board pseudo-legal move-generation bundle.
; Code: 15-byte leaper + 28-byte ray + 29-byte pawn = 72 bytes.
; Tables: 8-byte knight + 8-byte king/slider + 3-byte pawn = 19 bytes.
;
; Common input:
;   BP = source square, 0x88 mailbox format
;   BX = 1000h (256-byte signed-piece board base; BH=10h)
;   DI = destination byte-buffer offset
;   DS = ES; DF = 0
;   DS:1000h = signed board:
;     0 = empty; -1..-6 = moving side; +1..+6 = opponent;
;     80h sentinel in all invalid squares and bytes 80h..FFh.
;
; Entry points:
;   leaper (0): SI=knight_dirs or slider_dirs; CX=8.
;   ray (15): SI=slider_dirs; CX=4 bishop, SI+4/CX=4 rook,
;             SI=slider_dirs/CX=8 queen.
;   pawn (43): SI=pawn_dirs; CX=3; DH=+1 white or -1 black.
;
; Output: pseudo-legal destination square bytes at ES:DI; DI advances.
; The shared pawn routine distinguishes its first (forward) step from
; capture steps using CX, then uses signed comparisons to reject friends.
; No king safety, check, pins, castling, pawn double-step, promotion,
; or en passant. Component only, not a standalone game.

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
    cmp cx,3
    jne .pawn_capture
    cmp byte [bx],0
    jne .pawn_next
    jmp .pawn_emit
.pawn_capture:
    cmp byte [bx],0
    jle .pawn_next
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
