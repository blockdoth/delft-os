SHELL = /bin/bash
LOADER_BIN := src/loader.bin

# Setup tools
QEMU := qemu-system-arm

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

# Run the generate image with qemu and wait for debugger
.PHONY: qemu
qemu: all
	$(QEMU) -device loader,file=$(LOADER_BIN) -m 512M -serial stdio -monitor none -M raspi0 -cpu arm1176 -nographic -S -s
