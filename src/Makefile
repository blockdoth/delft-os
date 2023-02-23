SHELL = /bin/sh

.PHONY: all
all: loader

# Build loader
.PHONY: loader
loader:
	cd $(CURDIR)/loader && $(MAKE)

# Invoke clean for loader recursively
# Remove output files from build
.PHONY: clean
clean:
	cd $(CURDIR)/loader && $(MAKE) clean
	rm *.elf
