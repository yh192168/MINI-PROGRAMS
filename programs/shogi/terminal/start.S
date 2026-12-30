.text
.globl _start
.type _start,@function
_start:
    xorq %rbp, %rbp
#ifndef MINI_SHOGI_ASSUME_ELF_STACK_ALIGNMENT
    andq $-16, %rsp
#endif
    call tiny_terminal_main
    movl %eax, %edi
    movq $60, %rax
    syscall
    hlt
.size _start, .-_start
.section .note.GNU-stack,"",@progbits
