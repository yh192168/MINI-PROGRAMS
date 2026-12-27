bits 16
cpu 8086
org 100h

; 36-byte shared 8086 bishop/rook/queen pseudo-legal ray generator.
; 28-byte code kernel + 8-byte direction table.
;
; Input:
;   BP = source square in 0x88 mailbox format
;   BX = 1000h (256-byte sentinel board base; BH=10h)
;   SI = selected direction table address
;   CX = 4 for bishop or rook; 8 for queen
;   DI = destination byte-buffer offset
;   DS = ES; DF = 0
;   DS:1000h = 256-byte sentinel board:
;     valid squares: 0=empty, 1=friendly, 2=enemy
;     invalid 0x88 cells and bytes 80h..FFh = 1
;
; Output: pseudo-legal ray destinations, including the first enemy capture.
; Friendly blockers and border sentinels are not emitted.
; No king safety, pin, check, or attacked-square filtering.
; Caller chooses bishop_dirs, rook_dirs, or the combined queen directions.
; Register-preloaded component, not a standalone COM game.

start:
.directions:
    lodsb
    cbw
    mov dx,ax
    mov ax,bp
    add ax,dx
.ray:
    mov bl,al
    cmp byte [bx],1
    je .next
    stosb
    cmp byte [bx],0
    jne .next
    add ax,dx
    jmp .ray
.next:
    loop .directions
    ret

bishop_dirs:
    db -17,-15,15,17
rook_dirs:
    db -16,-1,1,16
