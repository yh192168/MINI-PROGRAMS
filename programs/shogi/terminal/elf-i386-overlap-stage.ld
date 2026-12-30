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

    .rodata : AT(ADDR(.rodata) - 0x00200000)
    {
        *(.rodata)
        *(.rodata.*)
    } :image

    .data : AT(ADDR(.data) - 0x00200000)
    {
        *(.data)
        *(.data.*)
    } :image

    __bss_start = .;
    .bss (NOLOAD) : AT(ADDR(.bss) - 0x00200000)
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
