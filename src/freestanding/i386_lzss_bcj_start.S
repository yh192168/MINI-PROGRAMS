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
    andl $0x0f, %edx
    addl $3, %edx
    andl $0x70, %eax
    shll $4, %eax
    movzbl (%esi), %ecx
    incl %esi
    orl %eax, %ecx
    incl %ecx

    movl %edi, %eax
    subl %ecx, %eax
.Lcopy_back_reference:
    movb (%eax), %cl
    movb %cl, (%edi)
    incl %eax
    incl %edi
    decl %edx
    jnz .Lcopy_back_reference
    jmp .Lnext_token

/* Restore x86 E8/E9 relative operands from absolute virtual targets. */
.Lbcj_start:
    movl $0x00204000, %esi
.Lbcj_scan:
    cmpl %edi, %esi
    jae .Lfinished
    movb (%esi), %al
    cmpb $0xe8, %al
    je .Lbcj_fix
    cmpb $0xe9, %al
    je .Lbcj_fix
    incl %esi
    jmp .Lbcj_scan

.Lbcj_fix:
    leal 5(%esi), %ecx
    cmpl %edi, %ecx
    ja .Lfinished
    movl 1(%esi), %eax
    subl %ecx, %eax
    movl %eax, 1(%esi)
    leal 5(%esi), %esi
    jmp .Lbcj_scan

.Lfinished:
    jmp *%ebx
