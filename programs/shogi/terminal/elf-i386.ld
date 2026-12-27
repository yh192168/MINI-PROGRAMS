OUTPUT_FORMAT("elf32-i386")
OUTPUT_ARCH(i386)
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
    *(.text .text.*)
    *(.rodata .rodata.*)
  } :image

  .data :
  {
    *(.data .data.*)
    *(.data.rel.ro .data.rel.ro.*)
  } :image

  .bss (NOLOAD) :
  {
    *(.bss .bss.*)
    *(COMMON)
  } :image

  /DISCARD/ :
  {
    *(.comment)
    *(.note*)
    *(.eh_frame*)
    *(.gcc_except_table*)
    *(.got*)
    *(.plt*)
    *(.dynamic*)
    *(.interp*)
    *(.gnu*)
  }
}
