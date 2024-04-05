//
// Created by imagifight on 3/31/24.
//

#include "stdlib/malloc.h"

#include "physical_allocator.h"
#include "stdlib/builtins.h"
#include "stdlib/math.h"


#define EMPTY               0b00
/** @warning "full" blocks could be marked as "partial"; see malloc() */
#define PARTIAL             0b01
#define FULL                0b10
#define OVERFLOW            0b11

// Gets the index of the left child of index i.
#define get_right(i) (2 * (i))

// Gets the index of the right child of index i.
#define get_left(i) (2 * (i) + 1)

// Gets the index of the parent of index i.
#define get_parent(i) ((i) / 2)


#define MAX_DEPTH           11
#define HEADER_SIZE         (1 << (MAX_DEPTH - 2))
#define MAX_ALLOCABLE       (1 << (MAX_DEPTH))

#define get_status(i)       (bucket.start[(i) / 32] >> ((i) % 32 * 2) & 0b11)
#define set_status(i, s)    (bucket.start[(i) / 32] |= (s) << ((i) % 32 * 2))

// abstraction representing the total pool of memory that malloc will play with
static bucket_t bucket = {nullptr};

/**
 * Initialize the memory allocator.
 */
static void malloc_init() {
    // for the time being, malloc will only use one page
    void *page = allocate_page();
    bucket.start = page;
    if (page == nullptr)
        return;
    memclr(page, PAGE_SIZE);
}

void *malloc(const size_t size) {
    // check if the bucket is initialized. it doesn't matter if size is
    // invalid, may as well get this out of the way
    if (bucket.start == nullptr) {
        // theoretically, this hsould run only once
        malloc_init();
        if (bucket.start == nullptr)
            // this means a page allocation failed
            // this is a catastrophic failure, nothing we can do
            return nullptr;
    }

    if (!size)
        // we can't allocate 0 bytes
        return nullptr;

    if (get_status(0) & FULL)
        // the root is full
        return nullptr;

    // the largest power of 2 that is smaller than (or equal to) size
    const u8 degree = msb(size);
    if (degree >= MAX_DEPTH)
        // too large
        return nullptr;

    // The root of the tree is located at index 0 and represents a block of
    // size 2^MAX_DEPTH. We want to find the largest block *smaller than* or
    // equal to the requested size, and attempt to overflow into its sibling if
    // necessary. We do this to minimize fragmentation.

    u16 index = 0;
    u8 depth = MAX_DEPTH;

    // search for the first block that can fit the requested size
    while (depth > degree) {
        const u16 left = get_left(index);
        if ((get_status(left) & FULL) == 0) {
            index = left;
            depth--;
            continue;
        }

        const u16 right = get_right(index);
        if ((get_status(right) & FULL) == 0) {
            index = right;
            depth--;
            continue;
        }

        // if (index % 2)
        // we are the right child. the left child is full, and so are we. but we are here because the parent
        // indicated that it is not full. this implies
    }

    // we are now at the desired depth and have found the desired block
    // we will now attempt to allocate it

    if (get_status(index) & FULL)
        // this should never happen, but just in case
        return nullptr;

    // end of the tree level
    // const u16 level_end = 1 << (MAX_DEPTH - degree + 1);
    // overflow size
    // const u16 remaining = size ^ (1 << degree);

    return nullptr;
}
