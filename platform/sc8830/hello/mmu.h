#include <stdint.h>
uint32_t mmu_enable(void);     /* renvoie SCTLR apres activation */
int mmu_alias_ok(void);
int mmu_fault_ok(void);
