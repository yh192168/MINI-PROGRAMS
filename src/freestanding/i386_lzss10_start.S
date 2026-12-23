.section .text.start,"ax",@progbits
.globl _start
.globl __payload_return
.globl __payload_delta_patch
.globl __output_end_patch

_start:
    call __payload_return
__payload_return:
    popl %esi
    .byte 0x81, 0xc6
__payload_delta_patch:
    .long 0

    movl $0x00204000, %edi
    movl %edi, %ebx
    .byte 0xbd
__output_end_patch:
    .long 0

.Lnext_token:
    cmpl %ebp, %edi
    jae .Lbcj_start
    lodsb
    testb $0x80, %al
    jnz .Lback_reference

    movzbl %al, %ecx
    incl %ecx
    rep movsb
    jmp .Lnext_token

.Lback_reference:
    movzbl %al, %eax
    movl %eax, %edx
    andl $0x1f, %edx
    addl $3, %edx
    andl $0x60, %eax
    shll $3, %eax
    movzbl (%esi), %ecx
    incl %esi
    orl %eax, %ecx
    incl %ecx

    movl %edi, %eax
    subl %ecx, %eax
.Lcopy_back_reference:
    /* rep movsb copies forward and preserves overlapping LZ references. */
    xchgl %esi, %eax
    movl %edx, %ecx
    rep movsb
    xchgl %esi, %eax
    jmp .Lnext_token

/* Restore x86 E8/E9 relative operands from absolute virtual targets. */
.Lbcj_start:
    movl $0x00204000, %esi
    subl $4, %edi
.Lbcj_scan:
    cmpl %edi, %esi
    jae .Lfinished
    lodsb
    andb $0xfe, %al
    cmpb $0xe8, %al
    jne .Lbcj_scan

.Lbcj_fix:
    movl (%esi), %eax
    leal 4(%esi), %ecx
    subl %ecx, %eax
    movl %eax, (%esi)
    leal 4(%esi), %esi
    jmp .Lbcj_scan

.Lfinished:
    jmp *%ebx
