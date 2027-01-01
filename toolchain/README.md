# ARM cross-compilation toolchain

The initial smoke target uses GNU Arm Embedded tools with the `arm-none-eabi-` prefix.

Expected commands:

- `arm-none-eabi-gcc`
- `arm-none-eabi-objdump`
- `arm-none-eabi-readelf`

The target is ARMv7-A Cortex-A7 in ARM state. The output is a freestanding ELF used to validate compilation and linking only.

On Debian or Ubuntu, the packaged toolchain is commonly available through:

```sh
sudo apt-get update
sudo apt-get install build-essential gcc-arm-none-eabi binutils-arm-none-eabi
```

Toolchain versions should be recorded in CI logs to make failures reproducible.
