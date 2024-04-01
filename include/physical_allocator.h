#ifndef PHYSICAL_ALLOCATOR_H
#define PHYSICAL_ALLOCATOR_H

#include "stdlib/types.h"

// 512MiB: 512 * KBYTES_IN_MBYTE * BYTES_IN_KBYTE * BITS_IN_BYTE
#define MAPPED_MEMORY           0x20000000

// Page has 2^12 bytes.
// 4KiB: 4 * BYTES_IN_KBYTE * BITS_IN_BYTE
#define PAGE_SIZE               4096

// NUM_PAGES * 2
// this includes the dummy 0-th node that we can't use
#define NUM_NODES               262144

// NUM_NODES - NUM_LEAF_NODES
// this includes the dummy 0-th node that we can't use
#define NUM_INTERNAL_NODES      131072

#define BITS_PER_NODE           2

// ENTRY_SIZE / BITS_PER_NODE
#define NODES_PER_ENTRY         16

// NUM_NODES / NODES_PER_ENTRY
#define NUM_ENTRIES             16384

// NUM_ENTRIES * ENTRY_SIZE / 4KB
#define PFA_PAGES               16

// Gets the index of the left child of index i.
#define l_child(i) (2 * (i))

// Gets the index of the right child of index i.
#define r_child(i) (2 * (i) + 1)

// Gets the index of the parent of index i.
#define parent(i) ((i) / 2)


typedef struct {
    uint8_t data[PAGE_SIZE];
} page_t;

typedef struct {
    uint32_t entries[NUM_ENTRIES];
} pfa_t;

/**
 * Find a free page, mark it as used and return it.
 * If it cannot find a free page, it will return NULL.
 * returns physical addresses
 */
void *allocate_page();

/**
 * Mark the page this pointer is in as free, then propagate it up the tree.
 * @param ptr pointer to the page to be freed
 */
[[gnu::unused]]
void free_page(void *ptr);

/**
 * Initialize the physical allocator
 * @param memory_start address of the first byte of the memory
 * @param memory_size  size of the memory
 */
void init_pa(const void *memory_start, uint32_t memory_size);

#endif
