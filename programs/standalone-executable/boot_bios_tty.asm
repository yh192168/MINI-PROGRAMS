bits 16
cpu 8086
org 0x7c00

; BIOS teletype profile: write '!' to the active text page's current cursor.
; Requires BIOS video text mode and a valid page-zero cursor.
; This variant uses INT 10h/AH=0Eh and therefore depends on BIOS video services.

start:
    xor bx,bx
    mov ax,0x0e21
    int 0x10
.halt:
    jmp short .halt

times 510-($-$$) db 0
dw 0xaa55
