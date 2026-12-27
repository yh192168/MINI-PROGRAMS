bits 16
cpu 8086
org 100h

; 87-byte 8086 pseudo-legal move-generation bundle.
; Three callable kernels + all embedded direction/condition tables.
;
; Common input contract:
;   BP = source square in 0x88 mailbox format
;   BX = 1000h (base of 256-byte sentinel board; BH=10h)
;   DI = destination byte-buffer offset
;   DS = ES; DF = 0
;   DS:1000h = 256-byte board:
;     valid squares: 0=empty, 1=friendly, 2=enemy
;     every invalid 0x88 cell and bytes 80h..FFh = 1
;
; Entry points and extra inputs:
;   leaper (offset 0):
;     SI=knight_dirs or king/slider direction table; CX=8.
;   ray (offset 15):
;     SI=leaper_ray_dirs; CX=4 for bishop, SI=leaper_ray_dirs+4
;     and CX=4 for rook, or SI=leaper_ray_dirs and CX=8 for queen.
;   pawn (offset 43):
;     SI=pawn_white or pawn_black; CX=3.
;
; Output: pseudo-legal destination square bytes at ES:DI.
; DI advances by one byte per output. CX returns zero.
;
; Scope limits:
;   - no king-safety, check, pin, or attacked-square filtering;
;   - no castling;
;   - pawns have one-square pushes and diagonal captures only;
;   - no pawn double-step, promotion choice, or en passant;
;   - callers choose the entry point and prepare registers/board.
; This is a callable move-generation bundle, not a standalone chess game.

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
    add ax,bp
    mov bl,al
    cmp byte [bx],dl
    jne .pawn_next
    stosb
.pawn_next:
    loop .pawn_direction
    ret

; Table offsets from file start: 59, 67, 75, 81.
knight_dirs:
    db -33,-31,-18,-14,14,18,31,33

; This single 8-entry table serves king leaper moves and all slider rays:
; bishop uses entries 0..3, rook 4..7, queen 0..7.
leaper_ray_dirs:
    db -17,-15,15,17,-16,-1,1,16

; Each pawn entry is {signed delta, required destination occupancy}.
pawn_white:
    db 16,0,15,2,17,2
pawn_black:
    db -16,0,-17,2,-15,2
