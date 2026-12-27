bits 16
cpu 8086
org 100h

; 83-byte shared pseudo-legal move-generation bundle.
; Common input:
;   BP = source square in 0x88 mailbox format
;   BX = 1000h (256-byte sentinel board base; BH=10h)
;   DI = destination byte-buffer offset
;   DS = ES; DF = 0
;   DS:1000h = 256-byte board:
;     valid squares: 0=empty, 1=friendly, 2=enemy
;     invalid 0x88 cells and bytes 80h..FFh = 1
;
; Entry points / extra inputs:
;   leaper (0): SI=knight_dirs or king_dirs; CX=8.
;   ray (15): SI=slider_dirs; CX=4 bishop, 4 rook (SI+4), or 8 queen.
;   pawn (43): SI=pawn_dirs; CX=3; DH=+1 white or -1 black.
;
; Output: pseudo-legal destination square bytes at ES:DI; DI advances.
; CX returns zero. Caller chooses entry/table and initializes registers.
; Pawn: one-step push and diagonal capture only.
; Missing: check legality, pins, castling, pawn double-step, promotion,
; en passant, standalone entry/I/O. This is not a complete game.

leaper:
.leaper_loop:
    lodsb
    cbw
    add ax,bp
    mov bl,al
    cmp byte [bx],1
    je .leaper_next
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
    cmp byte [bx],1
    je .ray_next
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
    lodsw
    mov dl,ah
    cbw
    imul dh
    add ax,bp
    mov bl,al
    cmp byte [bx],dl
    jne .pawn_next
    stosb
.pawn_next:
    loop .pawn_direction
    ret

; Data begins at offset 61; all tables included in 83-byte total.
knight_dirs:
    db -33,-31,-18,-14,14,18,31,33
slider_dirs:
    db -17,-15,15,17,-16,-1,1,16
pawn_dirs:
    db 16,0,15,2,17,2
