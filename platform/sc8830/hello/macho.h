#include <stdint.h>
/* Charge un Mach-O ARM dans la fenetre [base, base+taille[. Renvoie 0 si OK. */
int macho_load(const uint8_t *file, uint32_t length, uint32_t base, uint32_t size,
               uint32_t *entry);
