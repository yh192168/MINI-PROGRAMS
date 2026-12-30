OUTPUT_FORMAT("elf32-i386")
OUTPUT_ARCH(i386)
ENTRY(_start)

PHDRS
{
    image PT_LOAD FLAGS(7);
}

SECTIONS
{
    . = 0x00200000;
    .header : AT(0)
    {
        FILL(0x00)
        BYTE(0)
        . = . + 63;
    } :image

    . = 0x00200040;
    .text : AT(64)
    {
        KEEP(*(.text))
        KEEP(*(.text.start))
        *(.text.*)
    } :image

    .rodata : AT(LOADADDR(.text) + SIZEOF(.text))
    {
        *(.rodata)
        *(.rodata.*)
    } :image

    .data : AT(LOADADDR(.rodata) + SIZEOF(.rodata))
    {
        *(.data)
        *(.data.*)
    } :image

    __bss_start = .;
    .bss (NOLOAD) : AT(LOADADDR(.data) + SIZEOF(.data))
    {
        *(.bss)
        *(.bss.*)
        *(COMMON)
    } :image
    __bss_end = .;

    /DISCARD/ :
    {
        *(.comment)
        *(.note*)
        *(.eh_frame*)
        *(.gcc_except_table*)
        *(.gnu*)
        *(.interp)
        *(.dynamic)
        *(.dynsym)
        *(.dynstr)
        *(.hash)
        *(.plt*)
        *(.got*)
    }
}
