#ifndef PHYSICAL_ALLOCATOR_H
#define PHYSICAL_ALLOCATOR_H

#include <stdint.h>

void *allocate_page();
void free_page(void* ptr);
void init_pa(uint32_t memory_start, uint32_t memory_size);

#endif