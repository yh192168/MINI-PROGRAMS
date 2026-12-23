OUTPUT_FORMAT("elf32-i386")
OUTPUT_ARCH(i386)
ENTRY(_start)

SECTIONS
{
    . = 0x00200000;
    .header : AT(0)
    {
        FILL(0x00)
        BYTE(0)
        . = . + 63;
    }

    . = 0x00200040;
    .text : AT(64)
    {
        KEEP(*(.text.start))
        *(.text)
        *(.text.*)
    }

    __stub_end = .;

    /DISCARD/ :
    {
        *(.comment)
        *(.note*)
        *(.eh_frame*)
        *(.gnu*)
        *(.data)
        *(.bss)
    }
}
