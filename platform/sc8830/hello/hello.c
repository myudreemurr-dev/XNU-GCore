/*
 * Console de demarrage SM-G355H. Ecrit dans le framebuffer laisse par le
 * bootloader (fonctionne sur telephone, teste le 02/01/2027) et affiche ce que
 * le CPU et les ATAGS indiquent. Aucun acces aux peripheriques ni au stockage.
 */
#include <stdint.h>
#include "font.h"

#define FB       ((volatile uint16_t *)0x9d700000u)
#define WIDTH    480
#define HEIGHT   800
#define COLS     (WIDTH / 12)
#define ROWS     (HEIGHT / 18)

#define BLACK    0x0000
#define WHITE    0xFFFF
#define GREEN    0x07E0
#define YELLOW   0xFFE0

static int col, row;
static uint16_t ink = WHITE;

static void putch(char c)
{
    if (c == '\n' || col >= COLS) {
        col = 0;
        row++;
        if (c == '\n')
            return;
    }
    if (row >= ROWS)
        return;
    if (c >= 'a' && c <= 'z')
        c -= 32;
    if (c < 32 || c > 95)
        c = '?';
    for (int y = 0; y < 14; y++)
        for (int x = 0; x < 10; x++)
            if (font[c - 32][y / 2] & (0x10 >> (x / 2)))
                FB[(row * 18 + y + 2) * WIDTH + col * 12 + x + 1] = ink;
    col++;
}

static void print(const char *s)
{
    while (*s)
        putch(*s++);
}

static void hex(uint32_t v)
{
    print("0x");
    for (int i = 28; i >= 0; i -= 4)
        putch("0123456789ABCDEF"[(v >> i) & 15]);
}

static void line(const char *name, uint32_t v)
{
    ink = GREEN;
    print(name);
    ink = WHITE;
    hex(v);
    putch('\n');
}

/* Liste ATAGS : [taille en mots][identifiant][donnees]. */
static void atags(uint32_t addr)
{
    /* On ne lit que si le pointeur tombe au debut de la RAM et est aligne. */
    if (addr < 0x80000000u || addr >= 0x90000000u || (addr & 3)) {
        print("ATAGS : pointeur hors RAM\n");
        return;
    }
    const uint32_t *t = (const uint32_t *)addr;
    if (t[1] != 0x54410001u) {
        print("ATAGS : absents\n");
        return;
    }
    for (int n = 0; n < 32 && t[0] >= 2 && t[0] < 1024; n++, t += t[0]) {
        if (t[1] == 0x54410002u && t[0] >= 4) {          /* ATAG_MEM */
            line("RAM DEBUT   ", t[3]);
            line("RAM TAILLE  ", t[2]);
        } else if (t[1] == 0x54410009u) {                /* ATAG_CMDLINE */
            const char *s = (const char *)(t + 2);
            const char *end = (const char *)(t + t[0]);
            ink = YELLOW;
            print("\nLIGNE DE COMMANDE :\n");
            ink = WHITE;
            while (s < end && *s)
                putch(*s++);
            putch('\n');
        }
    }
}

void hello_main(uint32_t machine, uint32_t atags_addr, uint32_t cpsr, uint32_t load)
{
    uint32_t midr, sctlr;

    __asm__ volatile ("mrc p15, 0, %0, c0, c0, 0" : "=r"(midr));
    __asm__ volatile ("mrc p15, 0, %0, c1, c0, 0" : "=r"(sctlr));

    for (int i = 0; i < WIDTH * HEIGHT; i++)
        FB[i] = BLACK;

    ink = YELLOW;
    print("MEC. XNU-GCORE 0.2\n");
    print("STEVE N EST PAS CONTENT.\n\n");
    line("CHARGE A    ", load);
    line("CPU MIDR    ", midr);
    line("CPSR        ", cpsr);
    line("SCTLR       ", sctlr);
    line("MACHINE     ", machine);
    line("ATAGS       ", atags_addr);
    atags(atags_addr);
    ink = GREEN;
    print("\nFIN. RETIRE LA BATTERIE.\n");
    __asm__ volatile ("dsb");
}
