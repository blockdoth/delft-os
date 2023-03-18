#ifndef PHYSICAL_ALLOCATOR_H
#define PHYSICAL_ALLOCATOR_H

#include <stdint.h>

typedef struct {
    uint32_t data[4096];
} page_t;


/**
 * Initializes the physical allocator.
 */
void init_pa(uint32_t memory_start, uint32_t memory_size);

/**
 * Allocates a page
 */
page_t* allocate_page();

/**
 * Frees a page
 */
void free_page(page_t* page);

#endif