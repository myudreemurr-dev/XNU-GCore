#include <stdint.h>
#define PROGRAM_BASE 0xD0000000u
#define PROGRAM_SIZE 0x00100000u
uint32_t mmu_enable(void);     /* renvoie SCTLR apres activation */
int mmu_alias_ok(void);
int mmu_fault_ok(void);
