SHELL = /bin/sh

.PHONY: all
all: loader

.PHONY: loader
loader:
	cd $(CURDIR)/loader && $(MAKE)

.PHONY: clean
clean:
	cd $(CURDIR)/loader && $(MAKE) clean
	rm *.elf
