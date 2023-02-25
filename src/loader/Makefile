# Change default shell to bash
SHELL := /bin/bash

# Hardware specs
TARGET := arm-none-eabi
CPU := arm1176jzf-s
TARGET_EXEC := ../os.elf
LOADER_BIN := ../loader.bin

# Setup compiler
CC := clang
OBJCOPY := arm-none-eabi-objcopy

CFLAGS := --target=$(TARGET) -mcpu=$(CPU) -mfloat-abi=soft
LDFLAGS := --target=$(TARGET) -mcpu=$(CPU) -Wl,-T,$(CURDIR)/loader.ld -nostdlib

# Setup tools
QEMU := qemu-system-arm

# Source files
SOURCE_FILES := $(wildcard *.c) $(wildcard *.s)
BUILD_FILES := $(patsubst %.c, %.o, $(patsubst %.s, %.o, $(SOURCE_FILES)))

# Build all sources and link target executable
.PHONY: all
all: $(LOADER_BIN)

# Link target executable
$(LOADER_BIN): $(BUILD_FILES)
	$(CC) $(LDFLAGS) -o $(TARGET_EXEC) $(BUILD_FILES)
	$(OBJCOPY) $(TARGET_EXEC) -O binary $(LOADER_BIN)

# Build step for .c sources
%.o: %.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# Build step for .s sources
%.o: %.s
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# Remove the generated build directory
.PHONY: clean
clean:
	rm -f *.o

# Run the generate image with qemu and wait for debugger
.PHONY: qemu
qemu: all
	$(QEMU) -device loader,file=$(LOADER_BIN) -m 512M -serial stdio -monitor none -M raspi0 -cpu arm1176 -nographic -S -s
