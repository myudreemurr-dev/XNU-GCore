/* Le Mach-O de demonstration, embarque tel quel dans l'image. */
.section .rodata
.balign 4
.global demo_macho, demo_macho_end
demo_macho:
    .incbin "build/demo.macho"
demo_macho_end:
