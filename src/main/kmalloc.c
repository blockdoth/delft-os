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
        return nullptr;
    }

    meta_t *meta = metadata + metadata_size;
    block_t *blocks = block_tree + block_tree_size;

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

static void update_tree(block_t *block) {
    if (block == nullptr || block->parent == nullptr) return;

    println("propagating 0x{}", F((u32) block, .base = 16));

    block_t *parent = block->parent;
    const enum block_status old_parent_status = parent->status;
    block_t *other = parent->left == block ? parent->right : parent->left;

    switch (block->status) {
        case FREE:
            if (other->status == FREE) {
                parent->status = FREE;
                parent->left = nullptr;
                parent->right = nullptr;
                block->size = 0;
                other->size = 0;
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

static u16 compress(block_t *tree) {
    block_t *reader = tree;
    block_t *writer = tree;
    while (reader < tree + block_tree_size) {
        if (reader->size == 0) {
            reader++;
            continue;
        }
        *writer = *reader;
        writer++;
        reader++;
    }
    return reader - writer;
}

static block_t *allocate_block(block_t *block, size_t size) {
    if (block->status || size > block->size) return nullptr;
    if (block->size == size) {
        block->status = FULL;
        return block;
    }

    if (block_tree_size + 2 >= MAX_BLOCKS) {
        if (compress(block_tree) < 2) {
            block_tree = allocate_page();
            if (block_tree == nullptr) {
                print("kmalloc: block page\n");
                return nullptr;
            }
            memclr(block_tree, PAGE_SIZE);
            block_tree_size = 0;
        }
    }

    block->status = PARTIAL;

    block->left = block_tree + block_tree_size;
    block->left->ptr = block->ptr;
    block->left->left = nullptr;
    block->left->right = nullptr;
    block->left->parent = block;

    block->right = block_tree + block_tree_size + 1;
    block->right->left = nullptr;
    block->right->right = nullptr;
    block->right->parent = block;

    block_tree_size += 2;
    update_tree(block);

    if (block->size - size > size) {
        block->left->size = size;
        block->left->status = FULL;
        block->right->ptr = block->ptr + size;
        block->right->size = block->size - size;
        block->right->status = FREE;

        return block->left;
    }

    block->left->size = block->size - size;
    block->left->status = FREE;
    block->right->ptr = block->ptr + block->size - size;
    block->right->size = size;
    block->right->status = FULL;

    return block->right;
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
    if (block == nullptr || block->status == FULL || block->size < size) return nullptr;
    if (block->status == FREE && block->size >= size) return block;

    block_t *left = next_free_block(block->left, size);
    if (left != nullptr) return left;
    return next_free_block(block->right, size);
}

void print_blocks(block_t *block, u16 level) {
    if (block == nullptr) return;
    string_t str = {.start = &"EPF"[block->status], .length = 1};
    println("{}{} | {}b @ {}",
            F(indent(level)), F(str), F(block->size), F((u32) block->ptr, .base = 16));
    print_blocks(block->left, level + 1);
    print_blocks(block->right, level + 1);
}

void print_meta(meta_t *meta) {
    print(
        "\nmalloc meta\n===========\navailable: {}\n\nblocks\n------\n",
        F(meta->max_allocable)
    );
    print_blocks(meta->blocks, 1);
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

    // println("searching for block from 0x{}", F((u32) meta.blocks, .base = 16));

    // ReSharper disable once CppObjectMemberMightNotBeInitialized
    // find the next free block that can fit the requested size
    block_t *block = next_free_block(meta.blocks, size);
    if (block == nullptr)
        // no block was found
        return nullptr;

    // println("found block @ 0x{}", F((u32) block, .base = 16));

    // allocate the block
    const block_t *allocated = allocate_block(block, size);
    if (allocated == nullptr)
        // allocation failed(?!)
        return nullptr;
    print_meta(&meta);
    return allocated->ptr;
}

void kfree(void *ptr) {
    println("freeing 0x{}", F((u32) ptr, .base = 16));
    // find the block that contains the pointer
    for (u32 i = 0; i < metadata_size; ++i) {
        if (metadata[i].page > ptr || metadata[i].page + PAGE_SIZE < ptr) continue;
        block_t *block = metadata[i].blocks;
        while (block->ptr != ptr) {
            if (block->right != nullptr && block->right->ptr > ptr) block = block->left;
            else block = block->right;
            if (block == nullptr) goto failed;
        }
        while (block->left != nullptr || block->right != nullptr) {
            if (block->left != nullptr) block = block->left;
            else block = block->right;
        }
        println("found block @ 0x{}", F((u32) block, .base = 16));
        block->status = FREE;
        update_tree(block);
        print_meta(metadata + i);
        return;
    }
failed:
    println("failed to free 0x{}", F((u32) ptr, .base = 16));
}
