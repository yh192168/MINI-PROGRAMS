bits 16
cpu 8086
org 100h

; 31-byte shared 8086 knight/king pseudo-legal generator.
; The 15-byte kernel consumes two embedded 8-byte delta tables.
; Full image: 15 bytes code + 16 bytes tables = 31 bytes.
;
; Input:
;   BP = source square in 0x88 mailbox format
;   BX = 1000h (256-byte board base; BH=10h)
;   SI = selected table address in this image
;   CX = 8
;   DI = destination byte-buffer offset, capacity 8
;   DS = ES; DF = 0
;   DS:1000h = 256-byte sentinel board:
;     valid squares: 0=empty, 1=friendly, 2=enemy
;     all invalid 0x88 cells and bytes 80h..FFh = 1
;
; Output: pseudo-legal destination square bytes at ES:DI.
; DI advances by one byte per result; CX returns zero.
; This does not test king safety or attacked squares.
; Register-preloaded component, not a standalone COM game.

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
king_dirs:
    db -17,-16,-15,-1,1,15,16,17
