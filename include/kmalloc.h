#ifndef KMALLOC_H
#define KMALLOC_H
#include <stddef.h>
#include <stdlib/types.h>

enum block_status {
    FREE,
    PARTIAL,
    FULL
};

typedef struct block_struct {
    u16 size: 14;
    enum block_status status: 2;
    void *ptr;
    struct block_struct *parent;
    struct block_struct *left;
    struct block_struct *right;
} block_t;

typedef struct {
    void *page;
    block_t *blocks;
    u32 max_allocable;
} meta_t;

#define MAX_BLOCKS (PAGE_SIZE / sizeof(block_t))
#define MAX_PAGES 512


bool kmalloc_init();

void *kmalloc(size_t size);

void kfree(void *ptr);

void print_meta(meta_t *meta);

#endif //KMALLOC_H
