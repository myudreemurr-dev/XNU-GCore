.syntax unified
.cpu cortex-a7
.arm

.section .text.boot, "ax", %progbits
.global _start
.type _start, %function
.extern kernel_main

_start:
    cpsid   if

    /* This is a generic ELF smoke-test entry, not a Samsung boot entry. */
    ldr     sp, =__stack_top

    /* Clear BSS before entering C code. */
    ldr     r0, =__bss_start
    ldr     r1, =__bss_end
    mov     r2, #0
1:
    cmp     r0, r1
    bhs     2f
    str     r2, [r0], #4
    b       1b
2:
    bl      kernel_main

3:
    wfi
    b       3b

.size _start, . - _start
