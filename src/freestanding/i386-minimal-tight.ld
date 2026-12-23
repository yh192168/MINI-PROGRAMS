ENTRY(_start)

PHDRS
{
    image PT_LOAD FILEHDR PHDRS FLAGS(7);
}

SECTIONS
{
    . = 0x08048000 + SIZEOF_HEADERS;

    .text :
    {
        *(.text)
        *(.text.*)
    } :image

    .rodata :
    {
        *(.rodata)
        *(.rodata.*)
    } :image

    .data :
    {
        *(.data)
        *(.data.*)
    } :image

    .bss (NOLOAD) :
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
