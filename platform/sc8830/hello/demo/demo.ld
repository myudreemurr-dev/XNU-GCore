ENTRY(start)
SECTIONS
{
    . = 0xD0000000;
    .text : { *(.text.start) *(.text .text.*) *(.rodata .rodata.*) *(.data .data.*) }
    .bss : { *(.bss .bss.*) *(COMMON) }
    ASSERT(SIZEOF(.bss) == 0, "le programme de demo ne doit pas avoir de bss")
    /DISCARD/ : { *(.comment) *(.note*) *(.ARM.*) *(.eh_frame*) }
}
