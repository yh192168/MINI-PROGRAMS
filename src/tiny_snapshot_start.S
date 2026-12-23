.text
.globl _start
.type _start,@function
_start:
    xorq %rbp, %rbp
    andq $-16, %rsp
    call tiny_snapshot_main
    movl %eax, %edi
    movq $60, %rax
    syscall
    hlt
.size _start, .-_start

.section .note.GNU-stack,"",@progbits
