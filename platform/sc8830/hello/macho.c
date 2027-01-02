/*
 * Chargeur Mach-O 32 bits minimal : LC_SEGMENT et LC_UNIXTHREAD. Pas de dyld,
 * pas de signature, pas de relocalisation. Toute valeur lue est bornee.
 */
#include "macho.h"

static uint32_t rd(const uint8_t *p)
{
    return p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24;
}

int macho_load(const uint8_t *file, uint32_t length, uint32_t base, uint32_t size,
               uint32_t *entry)
{
    uint32_t off = 28, segments = 0, pc = 0;

    if (length < 28 || rd(file) != 0xFEEDFACEu)
        return 1;                               /* pas un Mach-O 32 bits */
    if (rd(file + 4) != 12 || rd(file + 12) != 2)
        return 2;                               /* pas un executable ARM */

    for (uint32_t n = rd(file + 16); n; n--) {
        if (off > length || length - off < 8)
            return 3;
        const uint8_t *c = file + off;
        uint32_t cmd = rd(c), len = rd(c + 4);
        if (len < 8 || (len & 3) || len > length - off)
            return 3;

        if (cmd == 1) {                         /* LC_SEGMENT */
            if (len < 56)
                return 3;
            uint32_t vm = rd(c + 24), vmsize = rd(c + 28);
            uint32_t from = rd(c + 32), count = rd(c + 36);
            if (vm < base || vm - base > size || vmsize > size - (vm - base))
                return 4;                       /* hors de la fenetre */
            if (count > vmsize || from > length || count > length - from)
                return 5;
            volatile uint8_t *to = (volatile uint8_t *)vm;
            for (uint32_t i = 0; i < vmsize; i++)
                to[i] = i < count ? file[from + i] : 0;
            segments++;
        } else if (cmd == 5) {                  /* LC_UNIXTHREAD */
            if (len < 84 || rd(c + 8) != 1 || rd(c + 12) != 17)
                return 6;
            pc = rd(c + 16 + 15 * 4);
        }
        off += len;
    }
    if (!segments || pc < base || pc - base >= size)
        return 6;

    /* Le CPU va executer ce qu'on vient d'ecrire. */
    __asm__ volatile ("dsb\n\tmcr p15, 0, %0, c7, c5, 0\n\tdsb\n\tisb" :: "r"(0) : "memory");
    *entry = pc;
    return 0;
}
