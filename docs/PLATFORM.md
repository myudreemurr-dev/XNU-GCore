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
