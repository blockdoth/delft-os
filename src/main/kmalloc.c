// ReSharper disable CppObjectMemberMightNotBeInitialized
#include "kmalloc.h"

#include "physical_allocator.h"
#include "stdlib/builtins.h"
#include "stdlib/format.h"

#define MAX_BLOCKS (PAGE_SIZE / sizeof(block_t))
#define MAX_PAGES 512

#define get_block(idx) (block_tree - 1 + (idx))

// make this 0 to disable logging
#if 1
#define mlog(fmt, ...) println("[kmalloc] " fmt, ##__VA_ARGS__)
#else
#define mlog(fmt, ...)
#endif

typedef struct {
    index_t idx: 9;
    void *ptr;
} free_block_t;


// static const int m = sizeof(block_t);

static meta_t metadata[MAX_PAGES] = {0};
static u16 metadata_size = 0;

static block_t *block_tree = nullptr;
static index_t block_tree_size = 0;
static index_t block_free_hint = 0;


static index_t create_block() {
    while (block_free_hint < block_tree_size && block_tree[block_free_hint].size)
        block_free_hint++;
    if (block_free_hint == block_tree_size)
        block_tree_size++;
    return ++block_free_hint;
}

static void free_block(const index_t block_idx) {
    if (block_idx == 0) return;
    mlog("freeing block {}", F(block_idx));
    block_t *block = get_block(block_idx);
    block->size = 0;
    // if (block->parent) {
    //     block_t *parent = get_block(block->parent);
    //     if (parent->left == block_idx)
    //         parent->left = 0;
    //     else
    //         parent->right = 0;
    // }
    if (block_idx < block_free_hint)
        block_free_hint = block_idx;
}


static meta_t *new_page() {
    mlog("allocating new page");
    // allocatable memory
    void *page = allocate_page();
    if (page == nullptr) {
        mlog("failed to allocate page\n");
        return nullptr;
    }

    meta_t *meta = metadata + metadata_size++;
    *meta = (meta_t){
        .blocks = 0,
        .page = page,
    };
    return meta;
}

static void propagate(const index_t block_idx) {
    // static_assert(sizeof(block_t) == 8, "block_t is not 8 bytes");
    if (block_idx == 0) return;
    const block_t *block = get_block(block_idx);

    // println("propagating {} 0x{} {}b", F(block_idx), F((u32) block, .base = 16), F(block->size));

    block_t *parent = get_block(block->parent);
    const index_t other_idx = parent->left == block_idx ? parent->right : parent->left;

    if (block->size == 0) {
        if (other_idx == 0)
            free_block(block->parent);
        else
            parent->status = PARTIAL;
        if (parent->left == block_idx)
            parent->left = 0;
        else
            parent->right = 0;
        if (block->parent == 0) {
            for (int i = 0; i < metadata_size; ++i) {
                if (metadata[i].blocks == block_idx) {
                    metadata[i].blocks = 0;
                    break;
                }
            }
        }
        return propagate(block->parent);
    }


    switch (block->status) {
        case PARTIAL: {
            parent->status = PARTIAL;
            break;
        }
        case FULL:
            if (get_block(other_idx)->status == FULL)
                parent->status = FULL;
            else
                parent->status = PARTIAL;
            break;
    }
    propagate(block->parent);
}

[[maybe_unused]]
static index_t compress(block_t *tree) {
    const block_t *reader = tree;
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
    block_tree_size = writer - tree;
    return reader - writer;
}

static void *allocate_block(const index_t block_idx, const size_t size, void *ptr) {
    mlog("attempting to allocate {}b block at idx {}", F(size), F(block_idx));

    block_t *block = get_block(block_idx);

    if (block->status || size > block->size)
        // can't allocate a block that is already allocated or too small
        return nullptr;

    if (block->size == size) {
        // block is the perfect size
        block->status = FULL;
        propagate(block_idx);
        return ptr;
    }

    // split the block
    mlog("splitting block {} into {} and {}", F(block_idx), F(size), F(block->size - size));
    block->status = PARTIAL;
    const index_t idx = create_block();
    block_t *new_block = get_block(idx);
    *new_block = (block_t){
        .left = 0,
        .parent = block_idx,
        .right = 0,
        .size = size,
        .status = FULL,
    };

    if (block->size - size > size) block->left = idx;
    else {
        block->right = idx;
        ptr += block->size - size;
    }

    propagate(idx);
    mlog("allocated block @ 0x{}", F((u32) ptr, .base = 16));
    return ptr;
}

static free_block_t next_free_block(const size_t size, const index_t block_idx, void *loc) {
    mlog("searching for block of size {} at idx {} from 0x{}", F(size, .base = 10), F(block_idx),
         F((u32) loc, .base = 16));

    if (block_idx == 0)
        // no block found
        return (free_block_t){0};

    block_t *block = get_block(block_idx);
    mlog("\tblock @ 0x{}: {}b {}", F((u32) block, .base = 16), F(block->size), F((u8) block->status));

    if (block->status == FULL || block->size < size)
        // not enough space in this block
        return (free_block_t){0};

    if (block->left) {
        // search the left branch
        free_block_t free = next_free_block(size, block->left, loc);
        if (free.idx) return free;

        if (block->right) {
            // search the right branch
            free = next_free_block(size, block->right, loc + get_block(block->left)->size);
            if (free.idx) return free;
            // no free block found
            return (free_block_t){0};
        }
        // no right branch, allocate a new block
        const index_t idx = create_block();
        block_t *new_block = get_block(idx);
        *new_block = (block_t){
            .left = 0,
            .parent = block_idx,
            .right = 0,
            .size = block->size - get_block(block->left)->size,
            .status = PARTIAL,
        };
        block->right = idx;
        return (free_block_t){idx, loc + get_block(block->left)->size};
    }
    // no left branch, allocate a new block
    const index_t idx = create_block();
    block_t *new_block = get_block(idx);
    *new_block = (block_t){
        .left = 0,
        .parent = block_idx,
        .right = 0,
        .size = block->right ? block->size - get_block(block->right)->size : size,
        .status = PARTIAL,
    };
    block->left = idx;
    return (free_block_t){idx, loc};
}

static free_block_t find_free_block(meta_t *meta, const size_t size) {
    if (meta->blocks == 0) {
        // create a new block
        const index_t idx = create_block();
        block_t *new_block = get_block(idx);
        *new_block = (block_t){
            .left = 0,
            .parent = 0,
            .right = 0,
            .size = PAGE_SIZE,
            .status = PARTIAL,
        };
        meta->blocks = idx;

        return (free_block_t){idx, meta->page};
    }
    return next_free_block(size, meta->blocks, meta->page);
}

static index_t find_block(const void *ptr, const index_t block_idx, const void *loc) {
    mlog("searching for block @ 0x{} from idx {} at 0x{}", F((u32) ptr, .base = 16), F(block_idx),
         F((u32) loc, .base = 16));
    if (block_idx == 0) return 0;
    if (loc > ptr)
        // we've gone too far
        return 0;

    const block_t *block = get_block(block_idx);

    if (!block->left && !block->right) {
        // we've reached a leaf
        if (loc == ptr)
            // found the block
            return block_idx;
        return 0;
    }


    // try the left branch
    index_t left = find_block(ptr, block->left, loc);
    if (left) return left;
    // try the right branch
    return find_block(ptr, block->right, loc + get_block(block->left)->size);
    // dont need to check if right is 0 because we know it's not a leaf
}

static void print_blocks(const index_t block_idx, u32 loc, const u16 level) {
    if (block_idx == 0) return;

    const block_t *block = get_block(block_idx);

    string_t str = {.start = &"PF"[block->status], .length = 1};
    println("{}{} | {}b @ 0x{} [{}]",
            F(indent(level)), F(str), F(block->size), F(loc, .base = 16), F(block_idx));

    if (!block->left && block->status == PARTIAL)
        println("{}E", F(indent(level + 1)));
    else
        print_blocks(block->left, loc, level + 1);

    if (!block->right && block->status == PARTIAL)
        println("{}E", F(indent(level + 1)));
    else
        print_blocks(block->right,
                     // loc + get_block(block->left)->size,
                     loc + block->size - (block->right ? get_block(block->right)->size : 0),
                     level + 1);
}

void print_meta(const meta_t *meta) {
    print("\nmalloc meta\n===========\nblocks\n------\n");
    print_blocks(meta->blocks, (u32) meta->page, 1);
}

bool kmalloc_init() {
    mlog("initializing kmalloc\nmax blocks: {}\nblock_t size: {}\nmax pages: {}", F(MAX_BLOCKS), F(sizeof(block_t),
             .base = 10), F(MAX_PAGES));
    block_tree = allocate_page();
    if (block_tree == nullptr) {
        mlog("block page allocation failed\n");
        return false;
    }
    memclr(block_tree, PAGE_SIZE);

    return new_page();
}


void *kmalloc(size_t size) {
    if (size == 0 || size > PAGE_SIZE)
        // we can't allocate 0 bytes or more than a page (for now)
        return nullptr;

    mlog("allocating {} bytes", F(size));

    meta_t *meta = nullptr;
    // search for a page that can fit the requested size
    for (u32 i = 0; i < metadata_size; i++) {
        if (metadata[i].blocks == 0) {
            mlog("found empty page");
            meta = metadata + i;
            break;
        }
        const block_t *root = get_block(metadata[i].blocks);
        if (root->status != FULL && root->size >= size) {
            meta = metadata + i;
            break;
        }
        // if we reach the end of the metadata, we need to allocate a new page
        if (i == metadata_size - 1) {
            meta = new_page();
            break;
        }
    }

    if (meta == nullptr) {
        mlog("failed to find page\n");
        return nullptr;
    }

    const free_block_t fb = find_free_block(meta, size);

    if (!fb.idx)
        // no block was found
        return nullptr;

    mlog("found block @ 0x{}", F((u32) fb.ptr, .base = 16));

    // allocate the block
    void *allocated = allocate_block(fb.idx, size, fb.ptr);
    if (allocated == nullptr)
        // allocation failed(?!)
        return nullptr;

    print_meta(meta);
    return allocated;
}

void kfree(void *ptr) {
    mlog("freeing 0x{}", F((u32) ptr, .base = 16));
    // find the block that contains the pointer
    for (u32 i = 0; i < metadata_size; ++i) {
        if (metadata[i].page > ptr || metadata[i].page + PAGE_SIZE <= ptr)
            continue;
        const index_t block_idx = find_block(ptr, metadata[i].blocks, metadata[i].page);
        if (!block_idx) break;
        index_t size = get_block(block_idx)->size;
        mlog("found block {} of size {}", F(block_idx), F(size));
        free_block(block_idx);
        memclr(ptr, size);
        propagate(block_idx);
        print_meta(metadata + i);
        return;
    }
    mlog("failed to free 0x{}", F((u32) ptr, .base = 16));
}
