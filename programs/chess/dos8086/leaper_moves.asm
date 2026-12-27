bits 16
cpu 8086
org 100h

; 35-byte generic 8086 leaper pseudo-legal destination generator.
; One 19-byte code kernel is shared by knight and king using two 8-byte
; signed-displacement tables. Complete file count includes both tables.
;
; Input:
;   BP = source square in 0x88 mailbox format (valid board square)
;   BX = 1000h (board base; BH=10h)
;   SI = chosen displacement table address within this file
;   CX = 8
;   DI = destination byte-buffer offset (capacity: 8 bytes)
;   DS = ES; DF = 0
;   DS:1000h = 128-byte 0x88 board: 0=empty, 1=friendly, 2=enemy
;
; Tables:
;   knight_dirs = eight knight deltas
;   king_dirs   = eight adjacent-square deltas
;
; Output: pseudo-legal destination square bytes at ES:DI.
; DI advances one byte per output; CX returns zero.
; Clobbers AX, BX, SI, CX, flags. BP preserved.
; No king safety, check, pin, or attacked-square filtering.
; Register-preloaded callable component; not a standalone game.

start:
.loop:
    lodsb
    cbw
    add ax,bp
    test al,88h
    jnz .next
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
