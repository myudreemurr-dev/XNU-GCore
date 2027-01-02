/*
 * Console de demarrage SM-G355H. Ecrit dans le framebuffer laisse par le
 * bootloader (fonctionne sur telephone, teste le 02/01/2027) et affiche ce que
 * le CPU et les ATAGS indiquent, puis fait defiler avec les boutons volume.
 * Peripheriques utilises : clavier et compteur systeme. Pas de stockage.
 * Compteur : timer_sc8830.c et pm_debug.h du meme noyau (1000 Hz).
 * Registres : drivers/input/keyboard/sc_keypad.c, board-kanas_w.c et
 * __regs_aon_apb.h du noyau AnDrOiiiD/android_kernel_samsung_kanas3gxx.
 */
#include <stdint.h>
#include "font.h"
#include "mmu.h"
#include "macho.h"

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
#define SYSCNT_CTL      REG(0x40230008u)
#define SYSCNT_MS       REG(0x4023000Cu)        /* millisecondes */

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

/* Les interruptions restent masquees : on scrute, sans attendre. */
static int keypad_poll(void)
{
    uint32_t raw = KPD_INT_RAW;
    uint32_t keys = KPD_KEYS;
    if (!(raw & 0x0F)) {
        if (raw & 0xF0)
            KPD_INT_CLR = 0xFFF;
        return KEY_NONE;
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
    return KEY_NONE;
}

static void timer_init(void)
{
    AON_EB0 |= 1u << 10;        /* horloge du compteur systeme */
    AON_RTC_EB |= 1u << 3;
    SYSCNT_CTL = 0;             /* pas d'interruption */
}

/* Le compteur change dans un autre domaine d'horloge : lire jusqu'a stabilite. */
static uint32_t millis(void)
{
    uint32_t a = SYSCNT_MS, b;
    while ((b = SYSCNT_MS) != a)
        a = b;
    return a;
}

/* Division par soustraction : le Cortex-A7 est compile ici sans libc. */
static uint32_t take(uint32_t *v, uint32_t unit)
{
    uint32_t n = 0;
    while (*v >= unit) {
        *v -= unit;
        n++;
    }
    return n;
}

static void chrono(uint32_t ms)
{
    char t[] = "CHRONO 00:00.0";
    take(&ms, 6000000u);        /* repart a zero apres 100 minutes */
    uint32_t m = take(&ms, 60000u), sec = take(&ms, 1000u);
    t[7] += take(&m, 10);
    t[8] += m;
    t[10] += take(&sec, 10);
    t[11] += sec;
    t[13] += take(&ms, 100);
    label(2, t, GREEN);
}

/* Appele par vectors.S si une exception imprevue survient. */
void fatal_c(uint32_t type, uint32_t lr)
{
    uint32_t dfsr, dfar;

    __asm__ volatile ("mrc p15, 0, %0, c5, c0, 0" : "=r"(dfsr));
    __asm__ volatile ("mrc p15, 0, %0, c6, c0, 0" : "=r"(dfar));
    col = 0;
    row = LINES - 4;
    for (int i = LINES - 4; i < LINES; i++)
        for (int j = 0; j < COLS; j++)
            text[i][j] = 0;
    ink = YELLOW;
    print(type == 1 ? "PLANTAGE : INSTRUCTION\n" :
          type == 2 ? "PLANTAGE : EXECUTION\n" : "PLANTAGE : DONNEES\n");
    line("PC          ", lr);
    line("DFAR        ", dfar);
    line("DFSR        ", dfsr);
    for (int i = 0; i < 4; i++)
        draw(33 + i, text[LINES - 4 + i], COLS, YELLOW);
    __asm__ volatile ("dsb");
}

extern const uint8_t demo_macho[], demo_macho_end[];
static int program_line;

/* Seul "service" offert au programme charge. */
static void program_say(const char *s)
{
    if (program_line < 31)
        label(program_line++, s, WHITE);
}

static void run_demo(void)
{
    uint32_t entry;

    label(27, "CHARGEMENT DU MACH-O...", WHITE);
    int err = macho_load(demo_macho, (uint32_t)(demo_macho_end - demo_macho),
                         PROGRAM_BASE, PROGRAM_SIZE, &entry);
    if (err) {
        label(27, "MACH-O REFUSE", YELLOW);
        return;
    }
    label(27, "MACH-O CHARGE, ON SAUTE DEDANS :", GREEN);
    program_line = 28;
    uint32_t result = ((uint32_t (*)(void (*)(const char *)))entry)(program_say);
    label(31, result == 0x42 ? "RETOUR DU PROGRAMME : OK" : "RETOUR DU PROGRAMME : ECHEC",
          result == 0x42 ? GREEN : YELLOW);
}

void hello_main(uint32_t machine, uint32_t atags_addr, uint32_t cpsr, uint32_t load)
{
    uint32_t midr, sctlr;

    __asm__ volatile ("mrc p15, 0, %0, c0, c0, 0" : "=r"(midr));
    __asm__ volatile ("mrc p15, 0, %0, c1, c0, 0" : "=r"(sctlr));

    for (int i = 0; i < WIDTH * HEIGHT; i++)
        FB[i] = BLACK;

    ink = YELLOW;
    print("XNU-GCORE 0.6\n");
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
    print("1. BOUTONS : OK\n2. HORLOGE : OK\n3. MEMOIRE VIRTUELLE : OK\n4. CHARGER UN NOYAU\n");
    ink = GREEN;
    print("\nFIN DU JOURNAL.\n");

    int total = row, top = 0;
    label(0, "VOL+ : MONTER    VOL- : DESCENDRE", YELLOW);
    label(1, "INIT CLAVIER...", WHITE);
    for (int i = 0; i < VIEW; i++)
        draw(TOP + i, text[i], COLS, color[i]);
    __asm__ volatile ("dsb");
    keypad_init();
    label(1, "CLAVIER PRET. HORLOGE...", WHITE);
    timer_init();
    uint32_t start = millis(), shown = 0xFFFFFFFFu;
    label(23, "ACTIVATION DE LA MMU...", WHITE);
    uint32_t after = mmu_enable();
    label(23, (after & 1) ? "MMU ACTIVE" : "MMU REFUSEE", (after & 1) ? GREEN : YELLOW);
    int ok = mmu_alias_ok();
    label(24, ok ? "TRADUCTION D'ADRESSE : OK" : "TRADUCTION D'ADRESSE : ECHEC", ok ? GREEN : YELLOW);
    ok = mmu_fault_ok();
    label(25, ok ? "ACCES INTERDIT BLOQUE : OK" : "ACCES INTERDIT BLOQUE : ECHEC", ok ? GREEN : YELLOW);
    if (after & 1)
        run_demo();
    label(1, "PRET", WHITE);
    for (;;) {
        uint32_t elapsed = millis() - start;
        if (elapsed - shown >= 100 || shown == 0xFFFFFFFFu) {
            shown = elapsed;
            chrono(elapsed);
            col = 0;
            row = LINES - 1;
            ink = WHITE;
            print("COMPTEUR ");
            hex(millis());
            draw(3, text[LINES - 1], COLS, WHITE);
        }

        int key = keypad_poll();
        if (key == KEY_NONE)
            continue;
        if (key == KEY_UP && top > 0)
            top -= (top > 3) ? 3 : top;
        if (key == KEY_DOWN && top < total - VIEW)
            top += (total - VIEW - top > 3) ? 3 : total - VIEW - top;
        label(1, key == KEY_UP ? "TOUCHE : VOL+" : key == KEY_DOWN ? "TOUCHE : VOL-" : "TOUCHE : AUTRE", WHITE);
        for (int i = 0; i < VIEW; i++)
            draw(TOP + i, text[top + i], COLS, color[top + i]);
        __asm__ volatile ("dsb");
    }
}
