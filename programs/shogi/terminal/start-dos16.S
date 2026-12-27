.code16
.text
.globl _start
.type _start,@function
_start:
    movw %cs, %ax
    movw %ax, %ds
    movw %ax, %es
#ifdef MINI_SHOGI_DOS_TEST_IO
    call dos_test_setup
#endif
    call tiny_terminal_main
#ifdef MINI_SHOGI_DOS_TEST_IO
    call dos_test_finish
#endif
    movw $0x4c00, %ax
    int $0x21
    hlt
.size _start, .-_start
