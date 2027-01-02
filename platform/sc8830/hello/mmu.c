/*
 * MMU en identite (adresse virtuelle = physique), descripteurs courts ARMv7,
 * sections de 1 Mo. Les caches restent eteints pour limiter les surprises.
 * Tout ce qui n'est pas declare ci-dessous provoque une faute.
 */
#include <stdint.h>
#include "mmu.h"

#define ALIAS       0xC0000000u         /* seconde vue du Mo qui contient le programme */
#define SECTION     2u
#define AP_RW       (3u << 10)
#define XN          (1u << 4)
#define NORMAL_NC   (SECTION | AP_RW | (1u << 12))
#define DEVICE      (SECTION | AP_RW | XN | (1u << 2))

static uint32_t table[4096] __attribute__((aligned(16384)));
static volatile uint32_t witness;

volatile uint32_t probe_active, probe_dfsr;
extern char vectors[];
void abort_stack_init(void);

static void map(uint32_t virt, uint32_t phys, uint32_t size_mb, uint32_t flags)
{
    for (uint32_t i = 0; i < size_mb; i++)
        table[(virt >> 20) + i] = ((phys >> 20) + i) << 20 | flags;
}

uint32_t mmu_enable(void)
{
    uint32_t sctlr;

    map(0x40000000u, 0x40000000u, 1024, DEVICE);    /* peripheriques */
    map(0x80000000u, 0x80000000u, 768, NORMAL_NC);  /* RAM, framebuffer compris */
    map(ALIAS, 0x80000000u, 1, NORMAL_NC | XN);
    map(PROGRAM_BASE, 0x81000000u, 1, NORMAL_NC);   /* programmes charges */

    abort_stack_init();
    __asm__ volatile ("mcr p15, 0, %0, c12, c0, 0" :: "r"(vectors));    /* VBAR */
    __asm__ volatile ("mcr p15, 0, %0, c2, c0, 2" :: "r"(0));           /* TTBCR */
    __asm__ volatile ("mcr p15, 0, %0, c2, c0, 0" :: "r"(table));       /* TTBR0 */
    __asm__ volatile ("mcr p15, 0, %0, c3, c0, 0" :: "r"(1));           /* DACR */
    __asm__ volatile ("mcr p15, 0, %0, c8, c7, 0" :: "r"(0));           /* TLB */
    __asm__ volatile ("mcr p15, 0, %0, c7, c5, 0" :: "r"(0));           /* I-cache */
    __asm__ volatile ("mcr p15, 0, %0, c7, c5, 6" :: "r"(0));           /* BP */
    __asm__ volatile ("dsb\n\tisb" ::: "memory");

    __asm__ volatile ("mrc p15, 0, %0, c1, c0, 0" : "=r"(sctlr));
    sctlr |= 1u;
    __asm__ volatile ("mcr p15, 0, %0, c1, c0, 0\n\tisb" :: "r"(sctlr) : "memory");
    __asm__ volatile ("mrc p15, 0, %0, c1, c0, 0" : "=r"(sctlr));
    return sctlr;
}

/* Ecrit par une adresse, relit par l'autre : prouve que la traduction agit. */
int mmu_alias_ok(void)
{
    volatile uint32_t *other =
        (volatile uint32_t *)(ALIAS | ((uint32_t)&witness & 0xFFFFFu));

    witness = 0;
    *other = 0x584E5547u;
    __asm__ volatile ("dsb" ::: "memory");
    return witness == 0x584E5547u;
}

/* Lit l'adresse 0, non declaree : une faute est le resultat attendu. */
int mmu_fault_ok(void)
{
    probe_dfsr = 0;
    probe_active = 1;
    __asm__ volatile ("ldr r3, [%0]\n\tdsb" :: "r"(0) : "r3", "memory");
    int faulted = !probe_active;
    probe_active = 0;
    return faulted && (probe_dfsr & 0x40F) == 0x5;  /* faute de traduction (section) */
}
