# Change default shell to bash
SHELL := /bin/bash

# Hardware specs
TARGET := arm
CPU := arm1176jzf-s
TARGET_EXEC := os.elf

# Setup compiler
CC := clang
CFLAGS := --target=$(TARGET) -mcpu=$(CPU) -mfloat-abi=soft

# Source and build directories
BUILD_DIR := ./build
SRC_DIR := ./src

# Object files to build executable from
LOADER_FILES := $(addprefix $(BUILD_DIR)/src/loader/,main.c.o boot.s.o)

# Add source directories to clang to find header files
INC_DIRS := $(shell find $(SRC_DIR) -type d)
CPPFLAGS := $(addprefix -I,$(INC_DIRS))

# Link os.elf from object file loader.a
.PHONY: all
all: loader
	ld -T $(SRC_DIR)/loader/kernel.ld -o $(BUILD_DIR)/os.elf $(BUILD_DIR)/loader.a

# Construct loader from object files
.PHONY: loader
loader: $(LOADER_FILES)
	$(CC) $(CFLAGS) $(CPPFAGS) $(LOADER_FILES) -o $(BUILD_DIR)/loader.a

# Build step for .c sources
$(BUILD_DIR)/%.c.o: %.c
	mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

# Build step for .s sources
$(BUILD_DIR)/%.s.o: %.s
	mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

# Remove the generated build directory
.PHONY: clean
clean:
	rm -r $(BUILD_DIR)

