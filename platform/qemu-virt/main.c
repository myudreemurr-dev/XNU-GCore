/* QEMU "virt" machine only. These addresses do NOT apply to the SM-G355H. */
#include <stdint.h>

#define UART0_DR (*(volatile uint32_t *)0x09000000u) /* PL011 data */
#define UART0_FR (*(volatile uint32_t *)0x09000018u) /* PL011 flags */
#define UART_TXFF (1u << 5)

static void putc_uart(char c)
{
    while (UART0_FR & UART_TXFF) {
    }
    UART0_DR = (uint32_t)c;
}

void kernel_main(void)
{
    for (const char *s = "MEC. XNU-GCore est vivant (dans QEMU).\r\n"; *s; s++)
        putc_uart(*s);

    for (;;) {
        __asm__ volatile ("wfi");
    }
}
