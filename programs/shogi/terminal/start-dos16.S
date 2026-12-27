.code16
.text
.globl _start
.type _start,@function
_start:
    movw %cs, %ax
    movw %ax, %ds
    movw %ax, %es
    call tiny_terminal_main
    movw $0x4c00, %ax
    int $0x21
    hlt
.size _start, .-_start
.section .note.GNU-stack,"",@progbits
