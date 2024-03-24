#include "stdlib/types.h"

#include "physical_allocator.h"
#include "constants.h"
#include "stdlib/format.h"

// The beginning of memory (should be NULL).
void *beginning;

// The (tree) datastructure storing the page allocation.
volatile pfa_t *pfa;

// Get the k-th 2-bit tuple from the array.
// Indexes can reach as much as 2^18 so we use uint32_t.
static uint32_t get(uint32_t k) {
    const uint32_t index = k / NODES_PER_ENTRY;
    const uint32_t offset = (k % NODES_PER_ENTRY) * BITS_PER_NODE;
    return (pfa->entries[index] >> offset) & 0b11; // 0x3 is the bit mask for 2 bits (0b11)
}

// Page has 2^12 bytes.
static int round_up_to_nearest_page_amount(const uint32_t size) {
    return (size + PAGE_SIZE - 1) / PAGE_SIZE;
}

// Set the k-th 2-bit tuple in the array.
static void set(uint32_t k, uint32_t value) {
    const uint32_t index = k / NODES_PER_ENTRY;
    const uint32_t offset = (k % NODES_PER_ENTRY) * BITS_PER_NODE;

    const uint32_t mask = ~(0b11 << offset);
    // Invert the mask to clear the bits at the offset

    pfa->entries[index] = (pfa->entries[index] & mask) | (value << offset);
    // Clear the bits at the offset and set the new value
}

// Gets the index of the frame the pointer is pointing to.
static uint32_t pointer_to_index(void *ptr) {
    const uint32_t point = (uint32_t)ptr;
    return NUM_INTERNAL_NODES + 1 + (point - (uint32_t)beginning) / PAGE_SIZE;
    // Pointer arithmetic done in bytes
    // The leaf nodes are in the upper half
    // Add 1 because we're 1-indexed because of trees
}

// Gets the physical address of the frame tracked in index i.
// Should be called with a leaf node
static void *index_to_pointer(uint32_t i) {
    return (char *) beginning + (i - NUM_INTERNAL_NODES) * PAGE_SIZE;
    // Pointer arithmetic done in bytes
    // remove the offset that the internal nodes add
}

// Checks if the index is a leaf node in the tree.
// As the bottom level of the tree has NUM_PAGES amount of entries, if the index is in the upper half then it must be a leaf.
static uint32_t is_leaf(uint32_t i) {
    return i >= NUM_INTERNAL_NODES && i < NUM_NODES ? 1 : 0;
}

// Gets the index of the left child of index i.
static uint32_t l_ch(uint32_t i) {
    return 2 * i;
}

// Gets the index of the right child of index i.
static uint32_t r_ch(uint32_t i) {
    return 2 * i + 1;
}

// Gets the index of the parent of index i.
static uint32_t parent(uint32_t i) {
    return i / 2;
}

// Propagate the state of the current node upwards, if the current node becomes fuller the parents also become fuller and vice versa.
static void update_state_upwards(uint32_t node) {
    // update states upwards
    while (node != 0) {
        const uint32_t l_index = l_ch(node);
        const uint32_t r_index = r_ch(node);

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

    //debug(get(1));
}

// Mark the page as used, set it as FULL and propagate the state upwards.
// Should only be used on leaf nodes (single pages) as it won't propagate the change downwards, making the bitmap inconsistent.
static void set_page_used(uint32_t node) {
    // update leaf
    set(node, FULL);

    node = parent(node);

    update_state_upwards(node);
}

// Find a free page, mark it as used and return it.
// If it cannot find a free page, it will return NULL.
void *allocate_page() {
    uint32_t node = 1;

    if (get(node) == FULL) return NULL;

    // track down leaf
    while (is_leaf(node) != 1) {
        const uint32_t l_index = l_ch(node);
        const uint32_t l = get(l_index);

        const uint32_t r_index = r_ch(node);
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

    // update leaf
    set(node, FULL);
    void *return_ptr = index_to_pointer(node);
    debug((uint32_t)return_ptr, .base = 16);
    debug(node);

    node = parent(node);

    update_state_upwards(node);

    return return_ptr;
}

// Mark the page this pointer is in as free, then propagate it up the tree.
void free_page(void *ptr) {
    uint32_t node = pointer_to_index(ptr);
    set(node, EMPTY);

    node = parent(node);

    update_state_upwards(node);
}

void init_pa(void *memory_start, uint32_t memory_size) {
    const uint32_t kernel_pages = round_up_to_nearest_page_amount((uint32_t)memory_start - VIRTUAL_OFFSET);
    uint32_t *shared_memory_start = (uint32_t *)memory_size;
    //const uint32_t missing_pages = round_up_to_nearest_page_amount(MAPPED_MEMORY - memory_size);

    // set begining of pfa to be right after end of kernel
    pfa = (pfa_t *) (kernel_pages * PAGE_SIZE);
    beginning = NULL;

    // zero out all pages allocated for pfa data structure
    for (uint32_t *iter = (uint32_t *)pfa; iter < (uint32_t *)pfa + PFA_PAGES * PAGE_SIZE; iter++) *iter = 0;

    // mark all kernel and pdf pages as used
    // TODO: make this actually mark the pages the kernel uses instead of just hoping the allocator will pick the right ones
    for (uint32_t i = 0; i != kernel_pages + PFA_PAGES; i++) debug((uint32_t)allocate_page(), .base = 16);

    // mark all non-existent pages as used. Those are the last amount(missing_pages) pages
    // 2 * NUM_ENTRIES - (p + 1) || for p = 0 -> right-most page
    //for (uint32_t i = 0; i != missing_pages; i++) set_page_used(2 * NUM_ENTRIES - (i + 1));
    for (uint32_t *iter = shared_memory_start; iter < (uint32_t *)MAPPED_MEMORY; iter += PAGE_SIZE / sizeof(uint32_t)) {
        //debug((uint32_t)iter, .base = 16);
        set_page_used(/*debug(*/pointer_to_index(iter)/*)*/);
    }

    debug((uint32_t)allocate_page());
}
