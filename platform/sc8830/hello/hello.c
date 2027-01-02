/*
 * Premier test materiel SM-G355H : dessine "MEC" dans le framebuffer laisse
 * par le bootloader. N'accede a aucun peripherique ni au stockage.
 *
 * Sources (noyau AnDrOiiiD/android_kernel_samsung_kanas3gxx, 8c09151) :
 *  - adresse de chargement : arch/arm/mach-sc/Makefile.boot (0x80008000)
 *  - ecran 480x800         : drivers/video/sprdfb/lcd/lcd_hx8369b_mipi_dtc.c
 *  - logo en RGB565        : drivers/video/sprdfb/sprdfb_dispc.c
 * lcd_base=9d700000 vient de la ligne de commande relevee sur le telephone.
 * NON VERIFIE sur materiel : que l'ecran relise encore cette zone a ce stade.
 */
#include <stdint.h>

#define FB       ((volatile uint16_t *)0x9d700000u)
#define WIDTH    480
#define HEIGHT   800

#define BLACK    0x0000
#define WHITE    0xFFFF
#define RED      0xF800
#define GREEN    0x07E0
#define BLUE     0x001F

static void rect(int x, int y, int w, int h, uint16_t color)
{
    for (int j = y; j < y + h; j++)
        for (int i = x; i < x + w; i++)
            FB[j * WIDTH + i] = color;
}

/* Lettres 5x7, un octet par ligne, bit 4 = colonne de gauche. */
static const uint8_t glyphs[3][7] = {
    { 0x11, 0x1B, 0x15, 0x15, 0x11, 0x11, 0x11 }, /* M */
    { 0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x1F }, /* E */
    { 0x0E, 0x11, 0x10, 0x10, 0x10, 0x11, 0x0E }, /* C */
};

void hello_main(void)
{
    const int s = 24;                   /* taille d'un "pixel" de lettre */

    rect(0, 0, WIDTH, HEIGHT, BLACK);
    for (int g = 0; g < 3; g++)
        for (int row = 0; row < 7; row++)
            for (int col = 0; col < 5; col++)
                if (glyphs[g][row] & (0x10 >> col))
                    rect(24 + g * 6 * s + col * s, 250 + row * s, s, s, WHITE);

    /* Bandes temoins : rouge, vert, bleu de gauche a droite. */
    rect(0, 600, 160, 80, RED);
    rect(160, 600, 160, 80, GREEN);
    rect(320, 600, 160, 80, BLUE);
    __asm__ volatile ("dsb");
}
