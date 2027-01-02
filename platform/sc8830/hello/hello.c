/*
 * Console de demarrage SM-G355H. Ecrit dans le framebuffer laisse par le
 * bootloader (fonctionne sur telephone, teste le 02/01/2027) et affiche ce que
 * le CPU et les ATAGS indiquent, puis fait defiler avec les boutons volume.
 * Peripherique utilise : le controleur de clavier seulement. Pas de stockage.
 * Registres : drivers/input/keyboard/sc_keypad.c, board-kanas_w.c et
 * __regs_aon_apb.h du noyau AnDrOiiiD/android_kernel_samsung_kanas3gxx.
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

#define LINES    64
#define VIEW     18                     /* lignes visibles du journal */
#define TOP      4                      /* premiere ligne du journal */

#define REG(a)          (*(volatile uint32_t *)(a))
#define KPD             0x40250000u
#define KPD_CTRL        REG(KPD + 0x00)
#define KPD_INT_EN      REG(KPD + 0x04)
#define KPD_INT_RAW     REG(KPD + 0x08)
#define KPD_INT_CLR     REG(KPD + 0x10)
#define KPD_POLARITY    REG(KPD + 0x18)
#define KPD_DEBOUNCE    REG(KPD + 0x1C)
#define KPD_LONG_CNT    REG(KPD + 0x20)
#define KPD_CLK_DIV     REG(KPD + 0x28)
#define KPD_KEYS        REG(KPD + 0x2C)
#define AON_EB0         REG(0x402E0000u)
#define AON_RST0        REG(0x402E0008u)
#define AON_RTC_EB      REG(0x402E0010u)

static char text[LINES][COLS];
static uint16_t color[LINES];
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
    if (row >= LINES)
        return;
    text[row][col++] = c;
    color[row] = ink;
}

/* Dessine une ligne de texte a la ligne d'ecran y. */
static void draw(int y0, const char *s, int n, uint16_t c16)
{
    for (int i = 0; i < COLS; i++) {
        char c = i < n ? s[i] : ' ';
        if (c >= 'a' && c <= 'z')
            c -= 32;
        if (c == 0)
            c = ' ';
        if (c < 32 || c > 95)
            c = '?';
        for (int y = 0; y < 18; y++)
            for (int x = 0; x < 12; x++) {
                int on = y >= 2 && y < 16 && x >= 1 && x < 11 &&
                         (font[c - 32][(y - 2) / 2] & (0x10 >> ((x - 1) / 2)));
                FB[(y0 * 18 + y) * WIDTH + i * 12 + x] = on ? c16 : BLACK;
            }
    }
}

static void label(int y, const char *s, uint16_t c16)
{
    int n = 0;
    while (s[n])
        n++;
    draw(y, s, n, c16);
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
            static const char key[] = "serialno=";
            int match = 0, hide = 0;
            while (s < end && *s) {
                char c = *s++;
                if (c == ' ')
                    hide = 0;
                putch(hide ? 'X' : c);
                match = (c == key[match]) ? match + 1 : (c == key[0]);
                if (match == 9) {
                    hide = 1;
                    match = 0;
                }
            }
            putch('\n');
        }
    }
}

enum { KEY_NONE, KEY_UP, KEY_DOWN, KEY_OTHER };

static void delay(volatile uint32_t n)
{
    while (n--) {
    }
}

static void keypad_init(void)
{
    AON_RST0 |= 1u << 8;
    delay(100000);
    AON_RST0 &= ~(1u << 8);
    AON_EB0 |= 1u << 8;
    AON_RTC_EB |= 1u << 1;
    KPD_INT_CLR = 0xFFF;
    KPD_POLARITY = 0xFFFF;
    KPD_CLK_DIV = 1;
    KPD_LONG_CNT = 0xC;
    KPD_DEBOUNCE = 0x5;
    KPD_INT_EN = 0x0FF;
    /* actif, lignes 0-1, colonnes 0-2 */
    KPD_CTRL = 1u | (3u << 16) | (7u << 8);
}

/* Attend un appui. Les interruptions restent masquees : on scrute. */
static int keypad_wait(void)
{
    for (;;) {
        uint32_t raw = KPD_INT_RAW;
        uint32_t keys = KPD_KEYS;
        if (!(raw & 0x0F)) {
            if (raw & 0xF0)
                KPD_INT_CLR = 0xFFF;
            continue;
        }
        KPD_INT_CLR = 0xFFF;
        for (int i = 0; i < 4; i++) {
            if (!(raw & (1u << i)))
                continue;
            uint32_t k = keys >> (8 * i);
            uint32_t c = k & 7, r = (k >> 4) & 7;
            /* hw_revision 6 : le noyau Samsung inverse VOL+ et VOL-. */
            if (c == 0 || c == 2)
                return r == 0 ? KEY_UP : KEY_DOWN;
            return KEY_OTHER;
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
    print("XNU-GCORE 0.3\n");
    print("STEVE N EST PAS CONTENT.\n\n");
    line("CHARGE A    ", load);
    line("CPU MIDR    ", midr);
    line("CPSR        ", cpsr);
    line("SCTLR       ", sctlr);
    line("MACHINE     ", machine);
    line("ATAGS       ", atags_addr);
    atags(atags_addr);
    ink = YELLOW;
    print("\nPROCHAINES ETAPES :\n");
    ink = WHITE;
    print("1. BOUTONS\n2. HORLOGE\n3. MEMOIRE VIRTUELLE\n4. CHARGER UN NOYAU\n");
    ink = GREEN;
    print("\nFIN DU JOURNAL.\n");

    int total = row, top = 0, count = 0;
    label(0, "VOL+ : MONTER    VOL- : DESCENDRE", YELLOW);
    label(1, "INIT CLAVIER...", WHITE);
    for (int i = 0; i < VIEW; i++)
        draw(TOP + i, text[i], COLS, color[i]);
    __asm__ volatile ("dsb");
    keypad_init();
    label(1, "CLAVIER PRET", WHITE);
    for (;;) {
        for (int i = 0; i < VIEW; i++)
            draw(TOP + i, text[top + i], COLS, color[top + i]);
        __asm__ volatile ("dsb");

        int key = keypad_wait();
        count++;
        if (key == KEY_UP && top > 0)
            top -= (top > 3) ? 3 : top;
        if (key == KEY_DOWN && top < total - VIEW)
            top += (total - VIEW - top > 3) ? 3 : total - VIEW - top;
        label(1, key == KEY_UP ? "TOUCHE : VOL+" : key == KEY_DOWN ? "TOUCHE : VOL-" : "TOUCHE : AUTRE", WHITE);
        col = 0;
        row = LINES - 1;
        ink = GREEN;
        print("APPUIS ");
        hex(count);
        print(" CODE ");
        hex(KPD_KEYS);
        draw(2, text[LINES - 1], COLS, GREEN);
    }
}
