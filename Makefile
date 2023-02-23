# Change default shell to bash
SHELL := /bin/bash

# Hardware specs
TARGET := arm
CPU := arm1176jzf-s

# Setup compiler
CC := clang
CFLAGS := --target=$(TARGET) -mcpu=$(CPU) -mfloat-abi=soft

# Directory definitions
BUILD_DIR := build
SRC_DIR := src

# Source files
LOADER_FILES := $(addprefix $(BUILD_DIR)/loader/,main.o boot.o)

# Link os.elf from object file loader.a
.PHONY: all
all: loader
	ld -T $(SRC_DIR)/loader/kernel.ld -o $(BUILD_DIR)/os.elf $(BUILD_DIR)/loader.a

# Construct loader from object files
.PHONY: loader
loader: $(LOADER_FILES)
	$(CC) $(CFLAGS) $(CPPFAGS) $(LOADER_FILES) -o $(BUILD_DIR)/loader.a

# Compile every .s file into an .o file
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) -c $(CFLAGS) $(CPPFLAGS) $< -o $@

# Compile every .s file into an .o file
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.s
	$(CC) $(CFLAGS) $< -o $@

# Clean build files
.PHONY: clean
clean:
	rm -rf $(BUILD_DIR)/

