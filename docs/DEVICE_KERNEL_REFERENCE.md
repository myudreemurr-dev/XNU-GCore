# SM-G355H vendor kernel reference

A public Linux kernel source tree specifically labelled for the Galaxy Core 2 SM-G355H is available here:

- https://github.com/AnDrOiiiD/android_kernel_samsung_kanas3gxx

Its README identifies the target as SM-G355H and documents this legacy build configuration:

- `ARCH=arm`
- `SUBARCH=arm`
- `CROSS_COMPILE=arm-eabi-`
- `kanas3g_hw04_defconfig`
- output under `arch/arm/boot/` (including `zImage`)

A second device tree for the Kanas SM-G355H/SM-G355M family is available at:

- https://github.com/ih24n69/android_device_samsung_kanas

That device tree documents the SC8830/SC7735S platform, Cortex-A7 CPU, Mali-400MP GPU and 720 MB memory class.

## Why this matters to XNU-GCore

This Linux source is a hardware reference and a way to learn the board's existing boot and driver assumptions. It is **not XNU**, and a Linux `zImage` is not an Odin package by itself.

The first practical device-specific build milestone should be a reproducible, host-side build of this vendor kernel source. That gives us a known-good reference for:

- board configuration and memory layout;
- interrupt controller and timer setup;
- serial console and early boot;
- display, storage and other SC8830 platform drivers;
- the Samsung boot image packaging expected by this generation of device.

Only after the boot image format and partition mapping have been independently verified should packaging for Odin even be considered.

## Safety boundary

Do not flash this reference kernel as part of XNU-GCore bring-up. Do not write to the recovery partition, change the PIT, enable Odin repartitioning, or overwrite TWRP. Keep all initial work on the Windows host and in source control.
