#ifndef PHYSICAL_ALLOCATOR_H
#define PHYSICAL_ALLOCATOR_H

#include "stdlib/stdint.h"

#define BITS_IN_BYTE    8
#define BITS_IN_KBYTE   8192
#define BITS_IN_MBYTE   8388608


// 512MiB: 512 * KBYTES_IN_MBYTE * BYTES_IN_KBYTE * BITS_IN_BYTE
#define MAPPED_MEMORY   0x20000000

// 4KiB: 4 * BYTES_IN_KBYTE * BITS_IN_BYTe
#define PAGE_SIZE       4096

// MAPPED_MEMORY / PAGE_SIZE
#define NUM_PAGES       131072

// NUM_PAGES * 2
// this includes the dummy 0-th node that we can't use
#define NUM_NODES       262144

// equal to NUM_PAGES
#define NUM_LEAF_NODES  131072

// NUM_NODES - NUM_LEAF_NODES
// this includes the dummy 0-th node that we can't use
#define NUM_INTERNAL_NODES 131072

#define BITS_PER_NODE   2
#define ENTRY_SIZE      32

// ENTRY_SIZE / BITS_PER_NODE
#define NODES_PER_ENTRY 16

// NUM_NODES / NODES_PER_ENTRY
#define NUM_ENTRIES     16384

// NUM_ENTRIES * ENTRY_SIZE / 4KB
#define PFA_PAGES       16

#define MMIO_BEGINING   0x20000000
#define MMIO_END        0x20FFFFFF


#define EMPTY           0b00
#define PARTIAL         0b01
#define FULL            0b10
#define INVALID         0b11


typedef struct {
    uint8_t data[PAGE_SIZE];
} page_t;

typedef struct {
    uint32_t entries[NUM_ENTRIES];
} pfa_t;

/**
 * Allocate a page
 */
void *allocate_page();

/**
 * Free a page
 * @param ptr pointer to the page to be freed
 */
void free_page(void *ptr);

/**
 * Initialize the physical allocator
 * @param memory_start address of the first byte of the memory
 * @param memory_size  size of the memory
 */
void init_pa(void *memory_start, uint32_t memory_size);

#endif
