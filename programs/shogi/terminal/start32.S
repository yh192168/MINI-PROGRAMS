.code32
.text
.globl _start
.type _start,@function
_start:
    andl $-16, %esp
    call tiny_terminal_main
    movl %eax, %ebx
    pushl $1
    popl %eax
    int $0x80
.size _start, .-_start
.section .note.GNU-stack,"",@progbits
