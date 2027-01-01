# Build status

The initial ARMv7 smoke-test build is configured in GitHub Actions.

- Workflow: `.github/workflows/armv7-build.yml`
- Target: `build/xnu-gcore-smoke.elf`
- Architecture flags: Cortex-A7, ARM state, freestanding
- Latest recorded CI run: **success** (run #1)

This verifies that the current smoke-test sources compile and link with GNU Arm Embedded. It does **not** verify execution on the SM-G355H, Samsung boot-image compatibility, device drivers, or an XNU port.
