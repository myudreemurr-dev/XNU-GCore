#include <stdint.h>

volatile uint32_t xnu_gcore_smoke_marker;

void kernel_main(void)
{
    xnu_gcore_smoke_marker = 0x584E5547u; /* "XNUG" */

    for (;;) {
        __asm__ volatile ("wfi");
    }
}
