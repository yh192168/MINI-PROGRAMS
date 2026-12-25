PHDRS
{
  image PT_LOAD FILEHDR PHDRS FLAGS(5);
}
SECTIONS
{
  . = 0x400000 + SIZEOF_HEADERS;
  .text : { *(.text .text.*) *(.rodata .rodata.*) } :image
  /DISCARD/ : { *(.comment) *(.note*) *(.eh_frame*) *(.data .data.*) *(.bss .bss.*) *(.got*) *(.plt*) *(.dynamic*) *(.interp*) *(.gnu*) }
}
