#include <stdint.h>

#include "physical_allocator.h"

#define NULL ((void *) 0)

void* begining;

uint32_t *pfa; 

// Get the k-th 2-bit tuple from the array
// Indexes can reach as much as 2^18 so we use uint32_t
static uint32_t get(uint32_t k) {
    uint32_t index = k / NODES_PER_ENTRY;
    uint32_t offset = (k % NODES_PER_ENTRY) * BITS_PER_NODE;
    return (pfa[index] >> offset) & 0x3; // 0x3 is the bit mask for 2 bits (0b11)
}

// page has 2^12 bytes
static int round_up_to_nearest_page_amount(uint32_t size) {
    uint32_t i = 0;
    uint32_t bytes = PAGE_SIZE;
    while (size >= bytes) {
	i ++;
	size -= bytes;
    }
    return i;
}

// Set the k-th 2-bit tuple in the array
static void set(uint32_t k, uint32_t value) {
    uint32_t index = k / NODES_PER_ENTRY;
    uint32_t offset = (k % NODES_PER_ENTRY) * BITS_PER_NODE;

    uint32_t mask = ~(0x3 << offset); 
    // Invert the mask to clear the bits at the offset
    
    pfa[index] = (pfa[index] & mask) | (value << offset); 
    // Clear the bits at the offset and set the new value
}

static uint32_t pointer_to_index(void* ptr) {
    char * addr = (char *) ptr;
    return (int) ((addr - (char *) begining) / PAGE_SIZE);
    // Pointer arithmetic done in bytes
}

static void* index_to_pointer(uint32_t i) {
    return (void* ) ((char *) begining + i * PAGE_SIZE);
    // Pointer arithmetic done in bytes
}

static uint32_t is_leaf(uint32_t i) {
    return (i >= NUM_PAGES && i < 2 * NUM_PAGES ? 1 : 0);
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
    while (node != 0)
    {
        uint32_t l_index = l_ch(node);
        uint32_t r_index = r_ch(node);

        uint32_t l = get(l_index);
        uint32_t r = get(r_index);

        if (l == EMPTY && r == EMPTY) {
            set(node, EMPTY);
        }
        else if (l == FULL && r == FULL) {
            set(node, FULL);
        } else {
            set(node, PARTIAL);
        }
        node = parent(node);
    }

    return;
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
   
    return;
}

void *allocate_page() {
    uint32_t node = 1;

    if (get(node) == FULL) return NULL;
    
    // track down leaf
    while (is_leaf(node) != 1)
    {
        uint32_t l_index = l_ch(node);
        uint32_t l = get(l_index);
        uint32_t l_1 = (l & 0b10) >> 1;
        uint32_t l_2 =  l & 0b01; 
    
        uint32_t r_index = r_ch(node);
        uint32_t r = get(r_index);
        uint32_t r_1 = (r & 0b10) >> 1;
        uint32_t r_2 =  r & 0b01;

        if (((!r_1) && l_1 && (!l_2)) ||
            ((!r_1) && r_2 && (!l_2))) {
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

void free_page(void * ptr) {
    uint32_t node = pointer_to_index(ptr);
    set(node, EMPTY);

    node = parent(node);
   
    update_state_upwards(node);
   
    return;
}

void init_pa(uint32_t memory_start, uint32_t memory_size) {
    uint32_t kernel_pages = round_up_to_nearest_page_amount(memory_start);
    uint32_t pfa_pages = 16; // = #entries * 4B / 4KB
    
    uint32_t missing_pages = round_up_to_nearest_page_amount((MAPPED_MEMORY) - memory_size);
    
    // set begining of pfa to be right after end of kernel
    pfa = (uint32_t *) (kernel_pages * PAGE_SIZE);
    begining = NULL;
    
    // zero out all pages allocated for pfa data structure
    for (uint32_t *iter = pfa; iter < pfa + pfa_pages * PAGE_SIZE; iter ++) *iter = 0;
    
    // mark all kernel and pdf pages as used
    for (uint32_t i = 0; i != kernel_pages + pfa_pages; i ++) allocate_page();    
    
    // mark all MMIO pages as used
    for (void *iter = (void *) MMIO_BEGINING; iter != (void *) MMIO_END; iter ++) set_page_used(pointer_to_index(iter));      
    
    // mark all non-existent pages as used. Those are the last amount(missing_pages) pages
    // 2 * NUM_ENTRIES - (p + 1) || for p = 0 -> right-most page 
    for (uint32_t i = 0; i != missing_pages; i ++) set_page_used(2 * NUM_ENTRIES - (i + 1));

    return;
}


/*
static char print_util_state(uint32_t s) {
    if (s == EMPTY) return 'E';
    else if (s == PARTIAL) return 'P';
    else if (s == FULL) return 'F';
    else return 'I';
}
*/

/*
static void print_first_k(int k) {
    printf("\n~~~~~~\n");
    for (int i = 0; i != k; i ++) {
        printf("Entry at %d: %c\n", i, print_util_state((int) get(NUM_ENTRIES + i)));
    }
    return;
}
*/

/*
static void test() {
    // printf("Before allocation: %c\n", print_util_state(get(1)));

    for (uint32_t i = 0; i != NUM_PAGES; i ++) {
        allocate_page();
    }

    // printf("After allocation: %c\n", print_util_state(get(1)));

    for (uint32_t i = 0; i != NUM_PAGES; i ++) {
        free_page((void *) ((char *) begining + i * PAGE_SIZE));
    }

    // printf("After deallocation: %c\n", print_util_state(get(1)));
}
*/

/*
int main() {

    begining = malloc(MAPPED_MEMORY);
    init_pa(begining, MAPPED_MEMORY);

    test();

    return 0;
}   
*/
