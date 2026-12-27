OUTPUT_FORMAT(binary)
ENTRY(_start)
SECTIONS
{
  . = 0x100;
  .text : { *(.text .text.*) *(.rodata .rodata.*) }
  .data : { *(.data .data.*) *(.data.rel.ro .data.rel.ro.*) }
  .bss (NOLOAD) : { *(.bss .bss.*) *(COMMON) }
  /DISCARD/ : { *(.comment) *(.note*) *(.eh_frame*) *(.gcc_except_table*) }
}
