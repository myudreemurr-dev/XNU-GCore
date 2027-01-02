/* Mini-programme a nous, emballe au format Mach-O. Il tourne en 0xD0000000. */
#include <stdint.h>

typedef void (*say_t)(const char *);

__attribute__((section(".text.start"))) uint32_t start(say_t say)
{
    say("BONJOUR DEPUIS UN PROGRAMME MACH-O");
    say((uint32_t)&start >= 0xD0000000u ? "J'HABITE EN 0XD0000000"
                                        : "JE NE SUIS PAS A LA BONNE ADRESSE");
    return 0x42;
}
