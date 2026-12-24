ENTRY(_start)

PHDRS
{
    image PT_LOAD FILEHDR PHDRS FLAGS(7);
}

SECTIONS
{
    . = 0x08048000 + SIZEOF_HEADERS;

    .text : ALIGN(4)
    {
        *(.text)
        *(.text.*)
    } :image

    .rodata : ALIGN(4)
    {
        *(.rodata)
        *(.rodata.*)
    } :image

    .data : ALIGN(4)
    {
        *(.data)
        *(.data.*)
    } :image

    .bss (NOLOAD) : ALIGN(4)
    {
        *(.bss)
        *(.bss.*)
        *(COMMON)
    } :image

    /DISCARD/ :
    {
        *(.comment)
        *(.note*)
        *(.eh_frame*)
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
