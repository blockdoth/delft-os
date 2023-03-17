#ifndef ALLOCATOR_H
#define ALLOCATOR_H

#include <stdint.h>

typedef struct {
    uint8_t data[4096];
} page_t;

void* allocate();
void dealloc(void* ptr);

#endif
