#ifndef MMIO_H
#define MMIO_H

#include "../stdlib/types.h"

#define MMIO_START 0x20000000

static inline void mmio_write_no_offset(uint32_t addr, uint32_t value) {
    *(volatile uint32_t *) addr = value;
}

static inline void mmio_write(uint32_t offset, uint32_t value) {
    *(volatile uint32_t *) (MMIO_START + offset) = value;
}

static inline uint32_t mmio_read(uint32_t offset) {
    return *(volatile uint32_t *) (MMIO_START + offset);
}

#endif
