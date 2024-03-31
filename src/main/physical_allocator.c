#include "stdlib/types.h"

#include "physical_allocator.h"
#include "constants.h"
#include "stdlib/format.h"

// global variables ------------------------------------------------------------------------------

// The beginning of memory (should be NULL).
static void *beginning;

// The (tree) datastructure storing the page allocation.
static pfa_t *pfa;


// utilities -------------------------------------------------------------------------------------

// Gets the index of the left child of index i.
#define l_child(i) (2 * (i))

// Gets the index of the right child of index i.
#define r_child(i) (2 * (i) + 1)

// Gets the index of the parent of index i.
#define parent(i) ((i) / 2)


// Page has 2^12 bytes.
static uint32_t round_up_to_nearest_page_amount(const uint32_t size) {
    return (size + PAGE_SIZE - 1) / PAGE_SIZE;
}

// Checks if the index is a leaf node in the tree.
// As the bottom level of the tree has NUM_PAGES amount of entries, if the
// index is in the upper half then it must be a leaf.
static uint32_t is_leaf(uint32_t i) {
    return i >= NUM_INTERNAL_NODES && i < NUM_NODES ? 1 : 0;
}

// Gets the index of the frame the pointer is pointing to.
static uint32_t pointer_to_index(void *ptr) {
    // don't return an out of bounds index
    if (ptr > (void *) MAPPED_MEMORY) {
        return 0;
    }

    const uint32_t point = (uint32_t) ptr;
    return NUM_INTERNAL_NODES + (point - (uint32_t) beginning) / PAGE_SIZE;
    // Pointer arithmetic done in bytes
    // The leaf nodes are in the upper half
}

// Gets the physical address of the frame tracked in index i.
// Should be called with a leaf node
static void *index_to_pointer(uint32_t i) {
    // don't return a pointer that's not in memory
    if (!is_leaf(i)) {
        return NULL;
    }

    return beginning + (i - NUM_INTERNAL_NODES) * PAGE_SIZE;
    // Pointer arithmetic done in bytes
    // remove the offset that the internal nodes add
}


// internal tree functions -----------------------------------------------------------------------


// Get the k-th 2-bit tuple from the array.
// Indexes can reach as much as 2^18 so we use uint32_t.
static uint8_t get(uint32_t k) {
    const uint32_t index = k / NODES_PER_ENTRY;
    const uint32_t offset = (k % NODES_PER_ENTRY) * BITS_PER_NODE;
    return (pfa->entries[index] >> offset) & 0b11; // 0x3 is the bit mask for 2 bits (0b11)
}


// Set the k-th 2-bit tuple in the array.
static bool set(uint32_t k, uint32_t value) {
    // don't write out of bounds...
    if (k > NUM_NODES) {
        return false;
    }

    const uint32_t index = k / NODES_PER_ENTRY;
    const uint32_t offset = (k % NODES_PER_ENTRY) * BITS_PER_NODE;

    const uint32_t mask = ~(0b11 << offset);
    // Invert the mask to clear the bits at the offset

    pfa->entries[index] = (pfa->entries[index] & mask) | (value << offset);
    // Clear the bits at the offset and set the new value
    return true;
}


// Propagate the state of the current node upwards, if the current node becomes
// fuller the parents also become fuller and vice versa.
static void update_state_upwards(uint32_t node) {
    // update states upwards
    while (node != 0) {
        const uint32_t l_index = l_child(node);
        const uint32_t r_index = r_child(node);

        const uint32_t l = get(l_index);
        const uint32_t r = get(r_index);

        if (l == EMPTY && r == EMPTY) {
            set(node, EMPTY);
        } else if (l == FULL && r == FULL) {
            set(node, FULL);
        } else {
            set(node, PARTIAL);
        }
        node = parent(node);
    }
}

// Mark the page as used, set it as FULL and propagate the state upwards.
// Should only be used on leaf nodes (single pages) as it won't propagate the
// change downwards, making the bitmap inconsistent.
static void *set_page_used(uint32_t node) {
    // update leaf
    if (!set(node, FULL)) return NULL;

    void *return_ptr = index_to_pointer(node);
    node = parent(node);
    update_state_upwards(node);

    return return_ptr;
}

// Public functions ------------------------------------------------------------------------------

// Find a free page, mark it as used and return it.
// If it cannot find a free page, it will return NULL.
// returns physical addresses
void *allocate_page() {
    uint32_t node = 1;

    if (get(node) == FULL) return NULL;

    // track down leaf
    while (is_leaf(node) != 1) {
        const uint32_t l_index = l_child(node);
        const uint32_t l = get(l_index);

        const uint32_t r_index = r_child(node);
        const uint32_t r = get(r_index);

        if (l == EMPTY || l == PARTIAL) {
            //left is not full so take it as it will allocate a lower page
            node = l_index;
        } else if (r == EMPTY || r == PARTIAL) {
            node = r_index;
        } else {
            println("we somehow got into a part of the tree that doesn't have space... inconsistent data?? (very bad)");
            debug(l_index);
            debug(r_index);
            return NULL;
        }
    }
    return set_page_used(node);
}

// Mark the page this pointer is in as free, then propagate it up the tree.
[[gnu::unused]]
void free_page(void *ptr) {
    uint32_t node = pointer_to_index(ptr);
    set(node, EMPTY);

    node = parent(node);

    update_state_upwards(node);
}

void init_pa(void *memory_start, uint32_t memory_size) {
    const void *physical_memory_start = memory_start - VIRTUAL_OFFSET;
    const uint32_t kernel_pages = round_up_to_nearest_page_amount((uint32_t) physical_memory_start);
    void *shared_memory_start = (void *) memory_size;

    // set begining of pfa to be right after end of kernel
    pfa = (pfa_t *) (kernel_pages * PAGE_SIZE);
    beginning = NULL;

    // zero out all pages allocated for pfa data structure
    for (uint32_t *iter = (uint32_t *) pfa;
         iter < (uint32_t *) pfa + PFA_PAGES * PAGE_SIZE / sizeof(uint32_t); iter++)
        *iter = 0;

    // mark all kernel and pfa pages as used
    for (void *iter = beginning; iter < (void *) pfa + PFA_PAGES * PAGE_SIZE; iter += PAGE_SIZE) {
        set_page_used(pointer_to_index(iter));
    }

    // mark all non-existent pages as used. Those are the pages used as shared
    // memory between the ARM core and the videocore
    for (void *iter = shared_memory_start; iter < (void *) MAPPED_MEMORY; iter += PAGE_SIZE) {
        set_page_used(pointer_to_index(iter));
    }
}
