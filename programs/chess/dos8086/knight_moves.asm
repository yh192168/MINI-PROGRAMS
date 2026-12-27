bits 16
cpu 8086
org 100h

; 35-byte 8086 knight pseudo-legal destination generator.
;
; Input:
;   BP = source square in 0x88 mailbox format (valid board square)
;   DI = destination byte-buffer offset (capacity: 8 bytes)
;   DS = ES
;   DF = 0
;   DS:1000h = 128-byte 0x88 board; 0=empty, 1=friendly, 2=enemy
;
; Output:
;   ES:[initial DI .. DI-1] = destination square bytes
;   DI points one byte past the last result; count = DI delta.
;
; Clobbers AX, BX, SI, CX, flags. BP is preserved.
; Does not test check, pin legality, or source-piece identity.
; This is a callable component, not a complete standalone COM game.

start:
    mov si,knight_dirs
    mov cx,8
.loop:
    lodsb
    cbw
    add ax,bp
    test al,88h
    jnz .next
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
