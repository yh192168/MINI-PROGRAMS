.code16
.text
.globl _start
.type _start,@function
_start:
    movw %cs, %ax
    movw %ax, %ds
    movw $0x3c00, %ax
    xorw %cx, %cx
    movw $filename, %dx
    int $0x21
    jc .exit
    movw %ax, %bx
    movw $message, %dx
    movw $message_end-message, %cx
    movw $0x4000, %ax
    int $0x21
    movw $0x3e00, %ax
    int $0x21
.exit:
    movw $0x4c00, %ax
    int $0x21
filename:
    .asciz "SMOKE.TXT"
message:
    .ascii "IA16 COM START OK"
message_end:
