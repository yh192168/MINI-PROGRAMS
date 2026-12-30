bits 16
cpu 8086
org 0x100

; Same caller-preloaded operation as the 20-byte Z80 selector:
;   BX = source address
;   DI = signed direction-list address
;   CX = number of offsets (1..8)
;   DS:board uses 00h for empty/enemy and nonzero for own/guard.
; Return: ZF=1 and SI=target on success; ZF=0 and CX=0 if none.
; Checks the first square on each direction; sufficient to find one
; pseudo-legal adjacent move, including the first step of sliders.

selector:
.loop:
    mov al,[di]
    inc di
    cbw
    add ax,bx
    xchg ax,si
    mov al,[si]
    or al,al
    jz .done
    loop .loop
.done:
    ret

vectors_common:
    db 0xff,0x01,0x0a,0xf6,0xf5,0xf7,0x09,0x0b
vectors_knight:
    db 0xeb,0xed
