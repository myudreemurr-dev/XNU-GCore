CROSS_COMPILE ?= arm-none-eabi-
CC      := $(CROSS_COMPILE)gcc
OBJDUMP := $(CROSS_COMPILE)objdump
READELF := $(CROSS_COMPILE)readelf

BUILD_DIR := build
TARGET    := $(BUILD_DIR)/xnu-gcore-smoke.elf

CFLAGS := -mcpu=cortex-a7 -marm -ffreestanding -fno-builtin \
          -fno-stack-protector -fno-unwind-tables \
          -fno-asynchronous-unwind-tables -Wall -Wextra -O2
LDFLAGS := -nostdlib -Wl,--build-id=none \
           -Wl,-T,kernel/linker.ld \
           -Wl,-Map,$(BUILD_DIR)/xnu-gcore-smoke.map

OBJECTS := $(BUILD_DIR)/boot.o $(BUILD_DIR)/main.o

.PHONY: all clean inspect

all: $(TARGET)

$(BUILD_DIR):
	mkdir -p $@

$(BUILD_DIR)/boot.o: kernel/arch/arm/boot.S | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/main.o: kernel/main.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -std=c11 -c $< -o $@

$(TARGET): $(OBJECTS) kernel/linker.ld
	$(CC) $(CFLAGS) $(LDFLAGS) $(OBJECTS) -lgcc -o $@

inspect: $(TARGET)
	$(READELF) -h -S $(TARGET)
	$(OBJDUMP) -d $(TARGET)

clean:
	rm -rf $(BUILD_DIR)

# QEMU virt test (no phone involved)
QEMU_ELF := $(BUILD_DIR)/xnu-gcore-qemu.elf

.PHONY: qemu

$(QEMU_ELF): $(BUILD_DIR)/boot.o platform/qemu-virt/main.c platform/qemu-virt/linker.ld
	$(CC) $(CFLAGS) -std=c11 -mno-unaligned-access -nostdlib -Wl,--build-id=none -Wl,-T,platform/qemu-virt/linker.ld $(BUILD_DIR)/boot.o platform/qemu-virt/main.c -lgcc -o $@

qemu: $(QEMU_ELF)
	qemu-system-arm -M virt -cpu cortex-a7 -m 128 -nographic -kernel $<

# Test materiel SM-G355H (voir docs/TEST_TELEPHONE.md)
HELLO_DIR := platform/sc8830/hello
HELLO_ELF := $(BUILD_DIR)/hello-g355h.elf
HELLO_BIN := $(BUILD_DIR)/hello-g355h.bin

.PHONY: hello test-hello

hello: $(HELLO_BIN)

$(HELLO_ELF): $(HELLO_DIR)/start.S $(HELLO_DIR)/hello.c $(HELLO_DIR)/font.h $(HELLO_DIR)/mmu.c $(HELLO_DIR)/mmu.h $(HELLO_DIR)/vectors.S $(HELLO_DIR)/macho.c $(HELLO_DIR)/macho.h $(HELLO_DIR)/payload.S $(BUILD_DIR)/demo.macho $(HELLO_DIR)/linker.ld | $(BUILD_DIR)
	$(CC) $(CFLAGS) -mno-unaligned-access -nostdlib -Wl,--build-id=none -Wl,-T,$(HELLO_DIR)/linker.ld $(HELLO_DIR)/start.S $(HELLO_DIR)/vectors.S $(HELLO_DIR)/hello.c $(HELLO_DIR)/mmu.c $(HELLO_DIR)/macho.c $(HELLO_DIR)/payload.S -lgcc -o $@

$(HELLO_BIN): $(HELLO_ELF)
	$(CROSS_COMPILE)objcopy -O binary $< $@

test-hello: $(HELLO_BIN)
	python3 tools/test_hello_qemu.py $<
	python3 tools/test_hello_qemu.py $< 0x90
	python3 tools/test_hello_qemu.py $< 0x80

$(BUILD_DIR)/demo.macho: $(HELLO_DIR)/demo/demo.c $(HELLO_DIR)/demo/demo.ld tools/make_macho.py | $(BUILD_DIR)
	$(CC) $(CFLAGS) -mno-unaligned-access -nostdlib -Wl,--build-id=none -Wl,-T,$(HELLO_DIR)/demo/demo.ld $(HELLO_DIR)/demo/demo.c -o $(BUILD_DIR)/demo.elf
	$(CROSS_COMPILE)objcopy -O binary $(BUILD_DIR)/demo.elf $(BUILD_DIR)/demo.bin
	python3 tools/make_macho.py $(BUILD_DIR)/demo.bin $@
