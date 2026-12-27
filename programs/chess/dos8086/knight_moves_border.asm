bits 16
cpu 8086
org 100h

; 31-byte 8086 knight generator using sentinel-filled 0x88 board padding.
;
; Input:
;   BP = source square in 0x88 mailbox format
;   DI = destination byte-buffer offset (capacity: 8 bytes)
;   DS = ES; DF = 0
;   BX is initialized internally to DS:1000h by setting BH=10h.
;   DS:1000h = 256-byte board:
;     valid squares: 0=empty, 1=friendly, 2=enemy
;     every invalid 0x88 square AND every byte 80h..FFh = 1 sentinel
;
; Output: destination square bytes at ES:[DI_initial..DI_final-1].
; DI advances one byte per result; count = DI delta.
; Clobbers AX, BX, SI, CX, flags. BP is preserved.
; Border sentinels replace the explicit 0x88 boundary test.

start:
    mov si,knight_dirs
    mov cx,8
.loop:
    lodsb
    cbw
    add ax,bp
    mov bl,al
    mov bh,10h
    cmp byte [bx],1
    je .next
    stosb
.next:
    loop .loop
    ret

knight_dirs:
    db -33,-31,-18,-14,14,18,31,33
