.section .text.start,"ax",@progbits
.globl _start
.globl __payload_return
.globl __payload_delta_patch
.globl __output_end_patch

_start:
    call __payload_return
__payload_return:
    popl %esi
    /* Patched by pack_lzss_elf32.py: ESI = compressed payload. */
    .byte 0x81, 0xc6
__payload_delta_patch:
    .long 0

    /* The decompressed game image is linked at 0x00204000. */
    movl $0x00204000, %edi
    movl %edi, %ebx
    /* Patched with the end of the decompressed file image. */
    .byte 0xbd
__output_end_patch:
    .long 0

.Lnext_token:
    cmpl %ebp, %edi
    jae .Lfinished
    lodsb
    testb $0x80, %al
    jnz .Lback_reference

    /* Literal token: length = token + 1. */
    movzbl %al, %ecx
    incl %ecx
    rep movsb
    jmp .Lnext_token

.Lback_reference:
    /* Token: 1 high bit, 3 distance high bits, 4 length bits. */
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

    /* Copy from output[-distance]; bytewise copy supports overlap. */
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
