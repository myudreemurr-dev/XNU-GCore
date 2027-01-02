# Platform baseline: Samsung SM-G355H

## Reported device facts

| Item | Current baseline |
|---|---|
| Device | Samsung Galaxy Core 2 |
| Model | SM-G355H |
| SoC identifier reported by Android | SC8830 |
| Board identifier reported by Android | SC7735S |
| CPU | ARMv7-A, Cortex-A7 |
| CPU features | NEON, VFPv4 |
| Android version | 4.4.2 |
| Usable RAM reported by `/proc/meminfo` | 724900 kB, approximately 708 MiB |
| Hardware revision | 6 |
| Bootloader property | G355HXXU0AOB3 |

These are device-reported observations. They are not yet a complete hardware specification.

## Known boot command line

The reported kernel command line includes:

```text
mem=768M init=/init ram=768M lcd_id=ID55c090 lcd_base=9d700000
initrd=0x85500000,0x5f7f7 hw_revision=6
androidboot.bootloader=G355HXXU0AOB3
```

This is recorded as evidence only. Do not treat these values as a verified memory map or reuse them as load addresses.

## Research still required

- Exact boot chain and image format used by this model.
- Kernel source and matching configuration for the exact device variant.
- Physical memory map, reserved regions, and secure-world boundaries.
- Interrupt controller, timer, clock, and power-management setup.
- UART/debug output routing and pin configuration.
- Display controller, panel timings, and framebuffer layout.
- eMMC controller and partition layout, read-only inspection first.
- Mali-400 MP2 integration and whether any useful public documentation exists.
- Device-tree usage versus board-file configuration in the vendor kernel.

## Safety boundary

The installed TWRP recovery and its partition are out of scope and must remain untouched. No flashing, repartitioning, bootloader modification, or recovery changes are part of the current milestones.

## Releve en bare metal (console XNU-GCore, 02/01/2027)

Lu sur un SM-G355H (photo de l'ecran, numero de serie volontairement omis).

| Valeur | Releve | Lecture |
|---|---|---|
| Adresse d'execution | `0x80008000` | confirme l'adresse de chargement |
| MIDR | `0x410FC074` | Cortex-A7 r0p4 |
| CPSR a l'entree | `0x600001D3` | mode SVC, IRQ et FIQ masquees |
| SCTLR | `0x00C5087A` | MMU et caches eteints, controle d'alignement actif |
| Numero de machine | `0x7DE` (2014) | passe dans r1 |
| ATAGS | `0x82000100` | passe dans r2 ; aucun ATAG_MEM affiche |
| Ligne de commande | `mem=768M`, `lcd_base=9d700000`, `initrd=0x85500000,...`, `hw_revision=6` | |

### Boutons volume (confirme sur telephone, 02/01/2027)

Controleur de clavier SC8830 en scrutation, colonne 2 : VOL+ = ligne 0
(octet d'etat `0x82`), VOL- = ligne 1 (`0x92`). Le defilement fonctionne.

### Compteur systeme (confirme sur telephone, 02/01/2027)

`0x4023000C`, active par les bits 10 (`APB_EB0`) et 3 (`APB_RTC_EB`).
Le chronometre fonctionne et les boutons repondent en meme temps.
La precision sur une longue duree n'a pas ete mesuree ici.

### MMU (confirme sur telephone, 02/01/2027)

Identite en sections de 1 Mo, caches eteints. La MMU s'active, le chronometre
et les boutons continuent de fonctionner.

### Chargeur Mach-O (confirme sur telephone, 02/01/2027)

Le programme de demonstration est charge en `0xD0000000`, s'execute et revient
(`RETOUR DU PROGRAMME : OK`).
