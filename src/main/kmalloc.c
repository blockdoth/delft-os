#include "kmalloc.h"

#include <physical_allocator.h>
#include <stdlib/builtins.h>
#include <stdlib/format.h>

#define FREE                0b00
#define PARTIAL             0b01
#define FULL                0b10


static meta_t metadata[MAX_PAGES] = {0};
static u32 metadata_size = 0;

static block_t *block_tree = nullptr;
static u32 block_tree_size = 0;

static meta_t *new_page() {
    // allocatable memory
    void *page = allocate_page();
    if (page == nullptr) {
        print("kmalloc: failed to allocate new page\n");
        return nullptr;
    }
    memclr(page, PAGE_SIZE);

    block_tree[block_tree_size] = (block_t){
        .size = PAGE_SIZE,
        .status = FREE,
        .ptr = page,
        .left = nullptr,
        .right = nullptr,
    };
    metadata[metadata_size] = (meta_t){
        .page = page,
        .max_allocable = PAGE_SIZE,
        .blocks = &block_tree[block_tree_size++],
    };
    return &metadata[metadata_size++];
}

static block_t *allocate_block(block_t *block, size_t size) {
    if (block->status || size > block->size) return nullptr;
    if (block->size == size) {
        block->status = FULL;
        return block;
    }

    block_t *left = block_tree + block_tree_size;
    *left = (block_t){
        .size = size,
        .status = FULL,
        .ptr = block->ptr,
        .left = nullptr,
        .right = nullptr,
    };
    block_t *right = block_tree + block_tree_size + 1;
    *right = (block_t){
        .size = block->size - size,
        .status = FREE,
        .ptr = (void *) ((u32) block->ptr + size),
        .left = nullptr,
        .right = nullptr,
    };

    block_tree_size += 2;

    block->status = PARTIAL;
    block->left = left;
    block->right = right;

    return left;
}

static block_t *next_free_block(block_t *block, size_t size) {
    if (block == nullptr) return nullptr;
    if (block->status == FREE && block->size >= size) return block;

    block_t *left = next_free_block(block->left, size);
    if (left != nullptr) return left;
    return next_free_block(block->right, size);
}

bool kmalloc_init() {
    block_tree = allocate_page();
    if (block_tree == nullptr) {
        print("kmalloc: failed to allocate block page\n");
        return false;
    }
    memclr(block_tree, PAGE_SIZE);
    return new_page();
}


void *kmalloc(size_t size) {
    if (size == 0 || size > PAGE_SIZE)
        // we can't allocate 0 bytes or more than a page (for now)
        return nullptr;

    meta_t meta;
    // search for a page that can fit the requested size
    for (u32 i = 0; i < metadata_size; i++) {
        if (metadata[i].max_allocable >= size) {
            meta = metadata[i];
            break;
        }
        // if we reach the end of the metadata, we need to allocate a new page
        if (i == metadata_size - 1) {
            meta = *new_page();
            break;
        }
    }

    // ReSharper disable once CppObjectMemberMightNotBeInitialized
    block_t *block = next_free_block(meta.blocks, size);
    if (block == nullptr) return nullptr;
    const block_t *allocated = allocate_block(block, size);
    if (allocated == nullptr) return nullptr;
    return allocated->ptr;
}
