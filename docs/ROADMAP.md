# Roadmap

## M0: Repository and toolchain

- [x] Establish project safety rules.
- [ ] Build a generic freestanding ARMv7 ELF in CI.
- [ ] Record compiler and linker versions for reproducibility.

## M1: Platform research

- [ ] Locate the exact SM-G355H kernel source and configuration.
- [ ] Identify the boot image format and boot hand-off contract from documented sources.
- [ ] Build a sourced hardware inventory for SC8830/SC7735S.
- [ ] Document memory, interrupt, timer, UART, storage, and display uncertainties.

## M2: Safe bring-up planning

- [ ] Define a non-destructive test strategy.
- [ ] Establish a debug/logging path without changing recovery.
- [ ] Review all proposed device interactions before any execution.

## M3: Kernel foundations

- [ ] Separate architecture-independent kernel code from ARM platform code.
- [ ] Prototype basic exception, interrupt, timer, and memory abstractions.
- [ ] Keep all early work host-buildable or emulator-testable where possible.

## M4: Darwin/XNU research

- [ ] Map XNU's ARM architecture support and historical 32-bit code paths.
- [ ] Identify the minimum Mach/BSD dependencies for an experimental port.
- [ ] Evaluate ABI, Mach-O, and userspace compatibility separately.
- [ ] Study iOS3DS and related community projects for reusable engineering ideas.

## Explicit non-goals for early milestones

- No claim of a bootable XNU port.
- No iOS framework or proprietary binary redistribution.
- No device flashing or partition changes.
- No changes to the existing TWRP recovery installation.
