//
// Created by imagifight on 3/31/24.
//

#ifndef MALLOC_H
#define MALLOC_H

#include <stddef.h>

#include "types.h"

typedef struct {
    u64 *start;
} bucket_t;


/**
 * Dynamically allocate memory.
 * @param size Number of bytes to allocate.
 * @return pointer to allocated memory, or nullptr if allocation failed.
 */
void *malloc(size_t size);

void free(void *ptr);

void *calloc(size_t nmemb, size_t size);

void *realloc(void *ptr, size_t size);

#endif //MALLOC_H
