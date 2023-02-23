SHELL = /bin/bash

.PHONY: all
all: src

.PHONY: src
src:
	cd $(CURDIR)/src && $(MAKE)

.PHONY: clean
clean:
	cd $(CURDIR)/src && $(MAKE) clean

