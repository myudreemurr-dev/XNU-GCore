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
