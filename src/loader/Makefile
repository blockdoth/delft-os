# Change default shell to bash
SHELL := /bin/bash

# Hardware specs
TARGET := arm-none-eabi
CPU := arm1176jzf-s
TARGET_EXEC := os.elf

# Setup compiler
CC := clang
OBJCOPY := arm-none-eabi-objcopy

CFLAGS := --target=$(TARGET) -mcpu=$(CPU) -mfloat-abi=soft
LDFLAGS := --target=$(TARGET) -mcpu=$(CPU) -Wl,-T,$(CURDIR)/loader.ld -nostdlib

# Setup tools
QEMU := qemu-system-arm

# Source files
SOURCES = $(wildcard *.c) $(wildcard *.s)
BUILD_FILES = $(patsubst %.c, %.o, $(patsubst %.s, %.o, $(SOURCES)))

# Link os.elf from object file loader.a
.PHONY: all
all: $(BUILD_FILES)
	$(CC) $(LDFLAGS) -o ../os.elf $(BUILD_FILES)
	$(OBJCOPY) ../os.elf -O binary ../loader.bin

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
	$(QEMU) -device loader,file=../loader.bin -m 512M -serial stdio -monitor none -M raspi0 -cpu arm1176 -nographic -S -s
