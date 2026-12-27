.text
.globl _start
.type _start,@function
_start:
    andq $-16, %rsp
    call tiny_terminal_main
    movl %eax, %edi
    movl $60, %eax
    syscall
    hlt
.size _start, .-_start
.section .note.GNU-stack,"",@progbits
