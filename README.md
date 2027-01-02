# XNU-GCore

Experimental research project exploring a possible Darwin/XNU-inspired system for the Samsung Galaxy Core 2 (SM-G355H, Spreadtrum SC8830/SC7735S, ARMv7-A Cortex-A7).

> **Status:** early research and toolchain bring-up. This repository is not a bootable XNU port and contains no flashable image.

## Safety rules

- The existing TWRP recovery partition and installation must remain untouched.
- No repartitioning, bootloader replacement, recovery modification, or device flashing is part of the initial development workflow.
- Hardware experiments must be non-destructive and based on documented sources.
- Do not redistribute proprietary Apple binaries, firmware, or frameworks.

## Initial target

- Device: Samsung Galaxy Core 2, SM-G355H
- SoC reported by the device: SC8830 / SC7735S
- CPU: ARMv7-A, Cortex-A7
- Android baseline: 4.4.2
- Reported usable RAM: approximately 708 MiB

These values are a working baseline, not a substitute for verified hardware documentation.

## Project layout

- `kernel/`: experimental freestanding ARM kernel bring-up
- `platform/sc8830/`: platform research and future adaptation
- `docs/`: platform notes, risks, and roadmap
- `toolchain/`: cross-compilation notes
- `.github/workflows/`: automated build checks

## First milestone

Build a tiny freestanding ARMv7 ELF with a cross-compiler in CI. This validates the build environment only. It does not initialise the phone's hardware, create a Samsung boot image, or produce something safe to flash.

## Build locally

Install GNU Make and the GNU Arm Embedded toolchain, then run:

```sh
make
```

On Windows, see [docs/WINDOWS_BUILD.md](docs/WINDOWS_BUILD.md) and run `scripts/build-windows.ps1` from PowerShell. The output is written to `build/`.

The initial GitHub Actions ARMv7 smoke-test build has completed successfully. See [docs/BUILD_STATUS.md](docs/BUILD_STATUS.md).

See [docs/ROADMAP.md](docs/ROADMAP.md) for staged goals, [docs/PLATFORM.md](docs/PLATFORM.md) for known facts, and [docs/DEVICE_KERNEL_REFERENCE.md](docs/DEVICE_KERNEL_REFERENCE.md) for the SM-G355H vendor-kernel reference.

## XNU

Les sources d'Apple sont liées en sous-module : voir [docs/XNU.md](docs/XNU.md).

## Essai dans QEMU

`make qemu` affiche une ligne sur une machine ARM virtuelle (pas sur le téléphone).
Quitter avec `Ctrl+A` puis `X`.

## Firmware

Les fichiers `.ipsw` restent en local (ignorés par Git) et ne doivent pas être publiés.
