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
    jae .Lfinished
    lodsb
    testb $0x80, %al
    jnz .Lback_reference

    movzbl %al, %ecx
    incl %ecx
    rep movsb
    jmp .Lnext_token

.Lback_reference:
    /* 12-bit distance (1..4096), 3-bit length (3..10). */
    movzbl %al, %eax
    movl %eax, %edx
    andl $0x07, %edx
    addl $3, %edx
    andl $0x78, %eax
    shll $5, %eax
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

.Lfinished:
    jmp *%ebx
