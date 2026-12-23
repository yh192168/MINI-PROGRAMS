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
    jae .Lrel16_start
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

/* Restore zero-padded signed-16-bit E8/E9 relative operands. */
.Lrel16_start:
    movl $0x00204000, %esi
    subl $4, %edi
.Lrel16_scan:
    cmpl %edi, %esi
    jae .Lfinished
    lodsb
    andb $0xfe, %al
    cmpb $0xe8, %al
    je .Lrel16_fix
    jmp .Lrel16_scan

.Lrel16_fix:
    cmpw $0x5aa5, 2(%esi)
    jne .Lrel16_skip
    movswl (%esi), %eax
    movl %eax, (%esi)
.Lrel16_skip:
    leal 4(%esi), %esi
    jmp .Lrel16_scan

.Lfinished:
    jmp *%ebx
