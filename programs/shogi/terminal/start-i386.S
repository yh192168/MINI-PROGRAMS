.global _start
.type _start,@function
.section .text.start,"ax",@progbits
_start:
    call tiny_terminal_main
    mov %eax,%ebx
    mov $1,%eax
    int $0x80
