#ifndef PHYSICAL_ALLOCATOR_H
#define PHYSICAL_ALLOCATOR_H

#include <stdint.h>

#define BITS_IN_BYTE 8
#define BITS_IN_KBYTE 1024 * BITS_IN_BYTE
#define BITS_IN_MBYTE 1024 * BITS_IN_KBYTE

// #define MAPPED_MEMORY (512 * KBYTES_IN_MBYTE * BYTES_IN_KBYTE * BITS_IN_BYTE) // 512 MiB
// #define PAGE_SIZE (4 * BYTES_IN_KBYTE * BITS_IN_BYTE) // 4 KiB

#define MAPPED_MEMORY 536870912
#define PAGE_SIZE 4096
// Both are in bytes

#define NUM_PAGES (MAPPED_MEMORY / PAGE_SIZE)
#define NUM_NODES (NUM_PAGES * 2)

#define BITS_PER_NODE 2
#define ENTRY_SIZE sizeof(uint32_t) * BITS_IN_BYTE
#define NODES_PER_ENTRY (ENTRY_SIZE / BITS_PER_NODE)

#define NUM_ENTRIES (NUM_NODES / NODES_PER_ENTRY)

#define MMIO_BEGINING 536870912
#define MMIO_END 553648127

#define EMPTY 0
#define PARTIAL 1
#define FULL 2
#define INVALID 3

typedef struct {
    uint8_t data[PAGE_SIZE];
} page_t;

void *allocate_page();
void free_page(void* ptr);
void init_pa(uint32_t memory_start, uint32_t memory_size);

#endif
