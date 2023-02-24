# Change default shell to bash
SHELL := /bin/bash

# Hardware specs
TARGET := arm-none-eabi
CPU := arm1176jzf-s
TARGET_EXEC := os.elf

# Setup compiler
CC := clang
CFLAGS := --target=$(TARGET) -mcpu=$(CPU) -mfloat-abi=soft
LDFLAGS := --target=$(TARGET) -mcpu=$(CPU) -Wl,-T,$(CURDIR)/kernel.ld -nostdlib

# Source files
SOURCES = $(wildcard *.c) $(wildcard *.s)
BUILD_FILES = $(patsubst %.c, %.o, $(patsubst %.s, %.o, $(SOURCES)))

# Link os.elf from object file loader.a
.PHONY: all
all: $(BUILD_FILES)
	$(CC) $(LDFLAGS) -o ../os.elf $(BUILD_FILES)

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
