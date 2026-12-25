bits 16
cpu 8086
org 0x7c00

; BIOS loads this boot sector at physical 0000:7C00.
; Write a bright "!" into the first VGA text cell, then remain in a short loop.
; No DOS, host OS, BIOS interrupt, or language runtime is called.

start:
    mov ax,0xb800
    mov es,ax
    mov ax,0x0e21
    mov [es:0],ax
.halt:
    jmp short .halt

times 510-($-$$) db 0
dw 0xaa55
