#ifndef KMALLOC_H
#define KMALLOC_H
#include <stddef.h>
#include <stdlib/types.h>

enum block_status {
    NOT_FULL,
    FULL
};

typedef u16 index_t;


typedef struct [[gnu::packed]] {
    u16 size: 13;
    enum block_status status: 1;
    index_t parent: 9;
    index_t left: 9;
    index_t right: 9;
} block_t;


typedef struct [[gnu::packed]] {
    void *page;
    index_t blocks: 9;
} meta_t;


bool kmalloc_init();

void *kmalloc(size_t size);

void kfree(void *ptr);

void print_meta(const meta_t *meta);

#endif //KMALLOC_H
