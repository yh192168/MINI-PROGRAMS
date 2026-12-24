ENTRY(_start)

PHDRS
{
    image PT_LOAD FILEHDR PHDRS FLAGS(7);
}

SECTIONS
{
    . = 0x400000 + SIZEOF_HEADERS;

    .text : ALIGN(8)
    {
        *(.text)
        *(.text.*)
    } :image

    .rodata : ALIGN(8)
    {
        *(.rodata)
        *(.rodata.*)
    } :image

    .data : ALIGN(8)
    {
        *(.data)
        *(.data.*)
    } :image

    .bss (NOLOAD) : ALIGN(8)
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
