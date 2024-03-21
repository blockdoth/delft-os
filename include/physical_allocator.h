#ifndef PHYSICAL_ALLOCATOR_H
#define PHYSICAL_ALLOCATOR_H

#include "stdlib/stdint.h"

#define BITS_IN_BYTE    8
#define BITS_IN_KBYTE   8192
#define BITS_IN_MBYTE   8388608


// 512MiB: 512 * KBYTES_IN_MBYTE * BYTES_IN_KBYTE * BITS_IN_BYTE
#define MAPPED_MEMORY   4294967296

// 4KiB: 4 * BYTES_IN_KBYTE * BITS_IN_BYTe
#define PAGE_SIZE       4096

// MAPPED_MEMORY / PAGE_SIZE
#define NUM_PAGES       131072

// NUM_PAGES * 2
#define NUM_NODES       262144

#define BITS_PER_NODE   2
#define ENTRY_SIZE      32

// ENTRY_SIZE / BITS_PER_NODE
#define NODES_PER_ENTRY 16

// NUM_NODES / NODES_PER_ENTRY
#define NUM_ENTRIES     16384

// NUM_ENTRIES * ENTRY_SIZE / 4KB
#define PFA_PAGES       16

#define MMIO_BEGINING   536870912
#define MMIO_END        553648127

// the address of the first unused byte in memory
// rounded up from expected max kernel size
#define MEMORY_START    ((uint32_t)&bss_end)

// empirical? TODO find out how to calculate this
#define MEMORY_END      0x9fffffff


// GFP flags
typedef uint32_t gfp_t;

#define __GFP_DMA      (gfp_t)0x01u
#define __GFP_HIGHMEM  (gfp_t)0x02u
#define __GFP_DMA32    (gfp_t)0x04u
#define __GFP_MOVABLE  (gfp_t)0x08u
#define __GFP_WAIT     (gfp_t)0x10u
#define __GFP_HIGH     (gfp_t)0x20u
#define __GFP_IO       (gfp_t)0x40u
#define __GFP_FS       (gfp_t)0x80u

#define GFP_DMA         ___GFP_DMA

#define GFP_NOWAIT	(GFP_ATOMIC & ~__GFP_HIGH)

/* GFP_ATOMIC means both !wait (__GFP_WAIT not set) and use emergency pool */
#define GFP_ATOMIC	(__GFP_HIGH)
#define GFP_NOIO	(__GFP_WAIT)
#define GFP_NOFS	(__GFP_WAIT | __GFP_IO)
#define GFP_KERNEL	(__GFP_WAIT | __GFP_IO | __GFP_FS)
#define GFP_USER	(__GFP_WAIT | __GFP_IO | __GFP_FS | __GFP_HIGH)


#define MARK_USED(index, order, area) __change_bit((index) >> (1+(order)), (area)->map)


typedef struct {
    uint8_t data[PAGE_SIZE];
} page_t;

typedef struct free_area_struct {
    // Linked list of free page blocks.
    struct free_area_struct *next;
    // A bitmap representing the state of a pair of buddies.
    uint64_t *map;
} free_area_t;

/**
 * Allocate a single page
 * @param gfp_mask flags for the allocation
 * @return struct
 */
void *allocate_page(/*gfp_t gfp_mask*/);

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
void init_pa(uint32_t memory_start, uint32_t memory_size);

#endif
