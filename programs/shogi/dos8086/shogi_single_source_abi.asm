bits 16
cpu 8086
org 0x100

; Same caller-preloaded ABI as the 20-byte Z80 selector:
;   BX = source address in a 256-byte board page
;   SI = signed direction-list address
;   CX = number of offsets (1..8)
;   DS:board uses 00h for empty/enemy and nonzero for own/guard.
; Return: ZF=1 and BX=target on success; ZF=0 and CX=0 if none.
; One-step availability is sufficient for a slider's first legal step.
; CLD makes the component independent of the caller's Direction Flag.

selector:
    cld
    mov dl,bl
.loop:
    lodsb
    add al,dl
    mov bl,al
    mov al,[bx]
    or al,al
    jz .done
    loop .loop
.done:
    ret

vectors_common:
    db 0xff,0x01,0x0a,0xf6,0xf5,0xf7,0x09,0x0b
vectors_knight:
    db 0xeb,0xed
