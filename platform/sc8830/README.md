# SC8830 / SC7735S platform notes

This directory will contain sourced platform research and, later, narrowly scoped hardware adaptation code.

## Current observations

- Target handset: Samsung SM-G355H.
- Android reports SoC identifier `sc8830` and board identifier `sc7735s`.
- CPU family: ARMv7-A Cortex-A7.

## Evidence policy

Do not add guessed register addresses, undocumented bitfields, copied vendor blobs, or code from sources with unclear licensing. Every hardware claim should include a source URL, source revision, and confidence level.

## Planned investigation

1. Exact vendor kernel source and defconfig.
2. Interrupt controller and timer.
3. UART and early console.
4. Physical memory layout and reserved regions.
5. Clocks, resets, and power domains.
6. Display and storage controllers.

No device-specific initialisation is implemented here yet.
