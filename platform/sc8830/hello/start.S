/* Entree chargee a 0x80008000, MMU eteinte (convention de boot Linux ARM). */
.syntax unified
.cpu cortex-a7
.arm

.section .text.boot, "ax", %progbits
.global _start
_start:
    b       1f
    .org    0x24
    .word   0x016f2818          /* magie zImage, au cas ou le bootloader la verifie */
    .word   _start
    .word   __image_end
1:
    mov     r4, r0              /* registres laisses par le bootloader */
    mov     r5, r1
    mov     r6, r2
    mrs     r7, cpsr
    cpsid   aif, #0x13          /* mode SVC, interruptions masquees */
    ldr     sp, =__stack_top
    ldr     r0, =__bss_start
    ldr     r1, =__bss_end
    mov     r2, #0
2:
    cmp     r0, r1
    strlo   r2, [r0], #4
    blo     2b
    mov     r0, r5              /* numero de machine */
    mov     r1, r6              /* ATAGS */
    mov     r2, r7              /* CPSR a l'entree */
    adr     r3, _start          /* adresse reelle d'execution */
    bl      hello_main
3:
    wfi
    b       3b
