SHELL = /bin/bash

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

