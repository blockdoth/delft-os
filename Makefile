SHELL = /bin/bash
LOADER_BIN := src/loader.bin

# Setup tools
QEMU := qemu-system-arm
GDB := gdb-multiarch

# TCP port for QEMU and GDB communication
PORT := 1337

# Needed to make the debug command work (needs commands to execute in one shell)
.ONESHELL:

.PHONY: all
all: src

# Execute make for source recursively
.PHONY: src
src:
	cd $(CURDIR)/src && $(MAKE)

# Execute clean for source recursively
.PHONY: clean
clean:
	cd $(CURDIR)/src && $(MAKE) clean

# Command for running the OS in the emulator
QEMU_COMMAND := $(QEMU) \
	-cpu arm1176 \
	-machine raspi0 \
	-nographic \
	-gdb tcp::$(PORT) \
	-S \
	-serial stdio \
	-m 512M \
	-monitor none \
	-device loader,file=$(LOADER_BIN)

# Run QEMU emulator
.PHONY: qemu
qemu: all
	$(QEMU_COMMAND)

# Run QEMU emulator and attach a debugger
.PHONY: debug
debug: all
	$(QEMU_COMMAND) &
	QEMU_PID=$$!
	$(GDB) -q ./src/os.elf -ex "target remote :$(PORT)"
	kill -9 $$QEMU_PID
