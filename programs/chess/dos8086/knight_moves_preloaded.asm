bits 16
cpu 8086
org 100h

; 27-byte register-preloaded 8086 knight pseudo-legal generator.
;
; Input:
;   BP = source square in 0x88 mailbox format
;   BX = 1000h (board base; BH must be 10h)
;   SI = address of the 8-byte direction table at the end of this image
;   CX = 8
;   DI = output word-buffer offset (capacity: 8 words)
;   DS = ES
;   DF = 0
;   DS:1000h = 128-byte board; 0=empty, 1=friendly, 2=enemy
;
; Output:
;   ES:[initial DI .. DI-1] = destination square words
;   DI points one byte past the last result; count = DI delta / 2
;   CX = 0
;
; Clobbers AX, BX, SI, CX, flags. BP is preserved.
; Caller must preload the registers and provide the board.
; This is a register-preloaded payload, not a standalone COM game.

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
    stosw
.next:
    loop .loop
    ret

knight_dirs:
    db -33,-31,-18,-14,14,18,31,33
