bits 16
cpu 8086
org 100h

; 22-byte inline fall-through knight generator.
;
; Layout:
;   0100h..0107h  direction table
;   0108h         entry point (caller jumps here)
;   0116h         continuation point (execution falls through here)
;
; Input:
;   BP = source square in 0x88 mailbox format
;   BX = 1000h (board base; BH=10h)
;   SI = 0100h (direction table address)
;   CX = 8
;   DI = destination byte-buffer offset (capacity: 8 bytes)
;   DS = ES; DF = 0
;   DS:1000h = 256-byte sentinel-filled board:
;     valid squares 0=empty, 1=friendly, 2=enemy
;     invalid squares and bytes 80h..FFh = 1 sentinel
;
; Output: destination square bytes at ES:[DI_initial..DI_final-1].
; DI advances one byte per result; CX returns zero.
; No RET: control falls through to the caller's continuation at 0116h.
; This is an inline payload, not a callable routine or standalone COM game.

knight_dirs:
    db -33,-31,-18,-14,14,18,31,33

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
