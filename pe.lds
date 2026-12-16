ENTRY(entry)
SECTIONS
{
  . = 0x140001000;
  .text : { *(.text .text.*) }
  . = ALIGN(4096);
  .rdata : { *(.rodata .rodata.*) BYTE(0) }
  . = ALIGN(4096);
  .data : { *(.data .data.*) *(.got .got.*) *(.bss .bss.*) *(COMMON) BYTE(0) }
  /DISCARD/ : { *(.comment) *(.note*) *(.eh_frame*) }
}
