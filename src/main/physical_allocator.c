#include "stdlib/types.h"

#include "physical_allocator.h"

#include <stdlib/format.h>


#ifndef NULL
// for some reason NULL is not defined in stdlib/types.h sometimes
#define NULL ((void *) 0)
#endif

#define EMPTY           0b00
#define PARTIAL         0b01
#define FULL            0b10
#define INVALID         0b11

void *beginning;

uint32_t *pfa;

// Get the k-th 2-bit tuple from the array
// Indexes can reach as much as 2^18 so we use uint32_t
static uint32_t get(uint32_t k) {
    const uint32_t index = k / NODES_PER_ENTRY;
    const uint32_t offset = (k % NODES_PER_ENTRY) * BITS_PER_NODE;
    return (pfa[index] >> offset) & 0x3; // 0x3 is the bit mask for 2 bits (0b11)
}

// page has 2^12 bytes
static int round_up_to_nearest_page_amount(const uint32_t size) {
    return (size + PAGE_SIZE - 1) / PAGE_SIZE;
}

// Set the k-th 2-bit tuple in the array
static void set(const uint32_t k, const uint32_t value) {
    const uint32_t index = k / NODES_PER_ENTRY;
    const uint32_t offset = (k % NODES_PER_ENTRY) * BITS_PER_NODE;

    const uint32_t mask = ~(0x3 << offset);
    // Invert the mask to clear the bits at the offset

    pfa[index] = (pfa[index] & mask) | (value << offset);
    // Clear the bits at the offset and set the new value
}

static uint32_t pointer_to_index(const void *ptr) {
    const char *addr = ptr;
    return (addr - (char *) beginning) / PAGE_SIZE;
    // Pointer arithmetic done in bytes
}

static void *index_to_pointer(const uint32_t i) {
    return (char *) beginning + i * PAGE_SIZE;
    // Pointer arithmetic done in bytes
}

static uint32_t is_leaf(uint32_t i) {
    return i >= NUM_PAGES && i < 2 * NUM_PAGES ? 1 : 0;
}

static uint32_t l_ch(uint32_t i) {
    return 2 * i;
}

static uint32_t r_ch(uint32_t i) {
    return 2 * i + 1;
}

static uint32_t parent(uint32_t i) {
    return i / 2;
}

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
}

// indexed in the following manner:
// 0th means left-most page
// 1st means second page
// ...
static void set_page_used(uint32_t node) {
    // update leaf
    set(node, FULL);

    node = parent(node);

    update_state_upwards(node);
}

void *allocate_page() {
    uint32_t node = 1;

    if (get(node) == FULL) return NULL;

    // track down leaf
    while (is_leaf(node) != 1) {
        const uint32_t l_index = l_ch(node);
        const uint32_t l = get(l_index);
        const uint32_t l_1 = (l & 0b10) >> 1;
        const uint32_t l_2 = l & 0b01;

        const uint32_t r_index = r_ch(node);
        const uint32_t r = get(r_index);
        const uint32_t r_1 = (r & 0b10) >> 1;
        const uint32_t r_2 = r & 0b01;

        if ((!r_1 && l_1 && !l_2) ||
            (!r_1 && r_2 && !l_2)) {
            // take right child
            node = r_index;
        } else {
            // take left child
            node = l_index;
        }
    }

    // update leaf
    set(node, FULL);
    void *return_ptr = index_to_pointer(node);

    node = parent(node);

    update_state_upwards(node);

    return return_ptr;
}

void free_page(void *ptr) {
    uint32_t node = pointer_to_index(ptr);
    set(node, EMPTY);

    node = parent(node);

    update_state_upwards(node);
}

void init_pa(uint32_t memory_start, const uint32_t memory_size) {
    const uint32_t kernel_pages = round_up_to_nearest_page_amount(memory_start);
    const uint32_t missing_pages = round_up_to_nearest_page_amount(MAPPED_MEMORY - memory_size);
    println("Physical Allocator:\n\tLO: 0x{}\n\tHI: 0x{}\n\tKernel Pages: 0x{}\n\tMissing Pages: 0x{}",
            F(memory_start, .base = 16), F(memory_size + memory_start, .base = 16),
            F(kernel_pages, .base = 16), F(missing_pages, .base = 16));

    // set begining of pfa to be right after end of kernel
    pfa = (uint32_t *) (kernel_pages * PAGE_SIZE);
    beginning = NULL;

    // zero out all pages allocated for pfa data structure
    for (uint32_t *iter = pfa; iter < pfa + PFA_PAGES * PAGE_SIZE; iter++) *iter = 0;

    // mark all kernel and pdf pages as used
    for (uint32_t i = 0; i != kernel_pages + PFA_PAGES; i++) allocate_page();

    // mark all MMIO pages as used
    for (const void *iter = (void *) MMIO_BEGINING; iter <= (void *) MMIO_END; iter += PAGE_SIZE / sizeof(void *))
        set_page_used(pointer_to_index(iter));

    // mark all non-existent pages as used. Those are the last amount(missing_pages) pages
    // 2 * NUM_ENTRIES - (p + 1) || for p = 0 -> right-most page
    for (uint32_t i = 0; i != missing_pages; i++) set_page_used(2 * NUM_ENTRIES - (i + 1));
}
