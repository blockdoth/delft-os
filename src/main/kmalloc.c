#include "kmalloc.h"

#include "physical_allocator.h"
#include "stdlib/builtins.h"
#include "stdlib/format.h"


static meta_t metadata[MAX_PAGES] = {0};
static u32 metadata_size = 0;

block_t *block_tree = nullptr;
static u32 block_tree_size = 0;


static meta_t *new_page() {
    // allocatable memory
    void *page = allocate_page();
    if (page == nullptr) {
        print("kmalloc: failed to allocate page\n");

        // TODO find out why the fuck this return statement causes the PA to fail????
        // return nullptr;
    }

    meta_t *meta = metadata + metadata_size;
    block_t *blocks = block_tree + block_tree_size + 1;

    meta->max_allocable = PAGE_SIZE;
    meta->page = page;
    meta->blocks = blocks;

    blocks->size = PAGE_SIZE;
    blocks->status = FREE;
    blocks->ptr = page;
    blocks->left = nullptr;
    blocks->right = nullptr;
    blocks->parent = nullptr;

    metadata_size++;
    block_tree_size++;

    return metadata;
}

static void update_tree(const block_t *block) {
    if (block == nullptr) return;

    block_t *parent = block->parent;
    const enum block_status old_parent_status = parent->status;
    const block_t *other = parent->left == block ? parent->right : parent->left;

    switch (block->status) {
        case FREE:
            if (other->status == FREE) {
                parent->status = FREE;
                parent->left = nullptr;
                parent->right = nullptr;
            } else
                parent->status = PARTIAL;
            break;
        case PARTIAL:
            parent->status = PARTIAL;
            break;
        case FULL:
            if (other->status == FULL)
                parent->status = FULL;
            else
                parent->status = PARTIAL;
            break;
    }

    if (old_parent_status != parent->status)
        update_tree(parent);
}

static block_t *allocate_block(block_t *block, size_t size) {
    if (block->status || size > block->size) return nullptr;
    if (block->size == size) {
        block->status = FULL;
        return block;
    }

    if(block_tree_size + 2 >= MAX_BLOCKS) {
        block_tree = allocate_page();
        if (block_tree == nullptr) {
            print("kmalloc: block page\n");
            return nullptr;
        }
        memclr(block_tree, PAGE_SIZE);
        block_tree_size = 0;
    }

    const bool left = block->size - size < size;

    block_t *a = block_tree + block_tree_size;
    *a = (block_t){
        .size = size,
        .status = FULL,
        .ptr = block->ptr,
        .left = nullptr,
        .right = nullptr,
        .parent = block
    };
    block_t *b = block_tree + block_tree_size + 1;
    *b = (block_t){
        .size = block->size - size,
        .status = FREE,
        .ptr = (void *) ((u32) block->ptr + size),
        .left = nullptr,
        .right = nullptr,
        .parent = block
    };

    block_tree_size += 2;

    block->status = PARTIAL;
    block->left = left ? a : b;
    block->right = left ? b : a;

    update_tree(block);
    return a;
}

// static block_t *next_leaf(block_t *block) {
//     if (block == nullptr) return nullptr;
//     if (block->left == nullptr && block->right == nullptr) {
//         // we are a leaf, find the next leaf
//         +if(block->parent == nullptr) return nullptr;
//         while (!is_left(block))
//             block = block->parent;
//
//     }
//
// }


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
        print("kmalloc: block page\n");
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
    // find the next free block that can fit the requested size
    block_t *block = next_free_block(meta.blocks, size);
    if (block == nullptr)
        // no block was found
        return nullptr;

    // allocate the block
    const block_t *allocated = allocate_block(block, size);
    if (allocated == nullptr)
        // allocation failed(?!)
        return nullptr;
    return allocated->ptr;
}
