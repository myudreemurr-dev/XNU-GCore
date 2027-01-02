ENTRY(_start)
SECTIONS
{
    . = 0x80008000;
    .text   : { KEEP(*(.text.boot)) *(.text .text.*) }
    .rodata : { *(.rodata .rodata.*) }
    .data   : { *(.data .data.*) . = ALIGN(4); }
    __image_end = .;
    .bss (NOLOAD) : ALIGN(4) { __bss_start = .; *(.bss .bss.*) *(COMMON) . = ALIGN(4); __bss_end = .; }
    .stack (NOLOAD) : ALIGN(16) { . += 16K; __stack_top = .; }
    /DISCARD/ : { *(.comment) *(.note*) *(.ARM.*) *(.eh_frame*) }
}
