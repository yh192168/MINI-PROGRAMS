bits 16
cpu 8086
org 100h

; 44-byte 8086 knight pseudo-legal destination generator.
;
; Input:
;   SI = source square in 0x88 mailbox format (valid board square)
;   DI = destination word-buffer offset (capacity: 8 words)
;   DS = ES
;   DF = 0
;   DS:1000h = 128-byte board; 0=empty, 1=friendly, 2=enemy
;
; Output:
;   ES:[DI-2*CX .. DI-1] = destination square words
;   CX = number of destinations
;
; Clobbers AX, BX, DX, BP, SI, flags.
; Does not test check, pin legality, or source-piece identity.
; This is a callable component, not a complete standalone COM game.

start:
    mov bp,si
    mov si,knight_dirs
    xor dx,dx
    mov cx,8
.loop:
    lodsb
    cbw
    add ax,bp
    test al,88h
    jnz .next
    mov bx,ax
    add bx,1000h
    cmp byte [bx],1
    je .next
    stosw
    inc dx
.next:
    loop .loop
    mov cx,dx
    ret

knight_dirs:
    db -33,-31,-18,-14,14,18,31,33
