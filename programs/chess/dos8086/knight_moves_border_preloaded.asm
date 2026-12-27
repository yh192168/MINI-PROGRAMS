bits 16
cpu 8086
org 100h

; 23-byte preloaded-register knight generator using border sentinels.
;
; Input:
;   BP = source square in 0x88 mailbox format
;   BX = 1000h (board base; BH must be 10h)
;   SI = address of the 8-byte direction table at the end of this image
;   CX = 8
;   DI = destination byte-buffer offset (capacity: 8 bytes)
;   DS = ES; DF = 0
;   DS:1000h = 256-byte sentinel-filled board:
;     valid squares: 0=empty, 1=friendly, 2=enemy
;     invalid 0x88 squares and all bytes 80h..FFh = 1 sentinel
;
; Output: destination square bytes at ES:[DI_initial..DI_final-1].
; DI advances one byte per result; CX returns zero.
; Clobbers AX, BX, SI, CX, flags. BP is preserved.
; Register-preloaded component only; not a standalone COM game.

start:
.loop:
    lodsb
    cbw
    add ax,bp
    mov bl,al
    cmp byte [bx],1
    je .next
    stosb
.next:
    loop .loop
    ret

knight_dirs:
    db -33,-31,-18,-14,14,18,31,33
