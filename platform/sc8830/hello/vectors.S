/* Table d'exceptions : sans elle, une erreur MMU fige l'ecran sans explication. */
.syntax unified
.cpu cortex-a7
.arm

.section .text, "ax", %progbits
.balign 32
.global vectors
vectors:
    b       .                   /* reset */
    b       v_undef
    b       .                   /* svc */
    b       v_pabt
    b       v_dabt
    b       .
    b       .                   /* irq (masquee) */
    b       .                   /* fiq (masquee) */

/* Acces de sonde volontaire : noter la faute et passer a l'instruction suivante. */
v_dabt:
    push    {r0, r1}
    ldr     r0, =probe_active
    ldr     r1, [r0]
    cmp     r1, #0
    beq     1f
    mov     r1, #0
    str     r1, [r0]
    mrc     p15, 0, r1, c5, c0, 0       /* DFSR */
    ldr     r0, =probe_dfsr
    str     r1, [r0]
    pop     {r0, r1}
    subs    pc, lr, #4
1:
    mov     r0, #3
    b       fatal
v_undef:
    mov     r0, #1
    b       fatal
v_pabt:
    mov     r0, #2
fatal:
    mov     r1, lr
    cps     #0x13
    ldr     sp, =__stack_top
    bl      fatal_c
2:
    b       2b

.global abort_stack_init
abort_stack_init:
    cps     #0x17                       /* mode abort */
    ldr     sp, =abort_stack_top
    cps     #0x13
    bx      lr

.section .bss
.balign 8
    .space  256
abort_stack_top:
