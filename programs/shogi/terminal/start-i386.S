.code32
.text
.globl _start
.type _start,@function
_start:
    xorl %ebp, %ebp
    andl $-16, %esp
    call tiny_terminal_main
    movl %eax, %ebx
    movl $1, %eax
    int $0x80
    hlt
.size _start, .-_start
.section .note.GNU-stack,"",@progbits
