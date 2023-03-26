#include <stdint.h>

#include "physical_allocator.h"

#define BITS_IN_BYTE 8
#define BITS_IN_KBYTE 1024 * BITS_IN_BYTE
#define BITS_IN_MBYTE 1024 * BITS_IN_KBYTE

// #define MAPPED_MEMORY (512 * KBYTES_IN_MBYTE * BYTES_IN_KBYTE * BITS_IN_BYTE) // 512 MiB
// #define PAGE_SIZE (4 * BYTES_IN_KBYTE * BITS_IN_BYTE) // 4 KiB

#define MAPPED_MEMORY 536870912
#define PAGE_SIZE 4096
// Both are in bytes

#define NUM_PAGES (MAPPED_MEMORY / PAGE_SIZE)
#define NUM_NODES (NUM_PAGES * 2)

#define BITS_PER_NODE 2
#define ENTRY_SIZE sizeof(uint32_t) * BITS_IN_BYTE
#define NODES_PER_ENTRY (ENTRY_SIZE / BITS_PER_NODE)

#define NUM_ENTRIES (NUM_NODES / NODES_PER_ENTRY)

#define EMPTY 0
#define PARTIAL 1
#define FULL 2
#define INVALID 3

#define NULL ((void *) 0)

void* begining;

uint32_t *pfa; 

// Get the k-th 2-bit tuple from the array
uint32_t get(uint32_t k) {
    uint32_t index = k / NODES_PER_ENTRY;
    uint32_t offset = (k % NODES_PER_ENTRY) * BITS_PER_NODE;
    return (pfa[index] >> offset) & 0x3; // 0x3 is the bit mask for 2 bits (0b11)
}

// page has 2^12 bytes
static int round_up_to_nearest_page_amount(int size) {
    int i = 0;
    int bytes = 4096;
    while (size >= bytes) {
	i ++;
	size -= bytes;
    }
    return i;
}

// Set the k-th 2-bit tuple in the array
void set(uint32_t k, uint32_t value) {
    uint32_t index = k / NODES_PER_ENTRY;
    uint32_t offset = (k % NODES_PER_ENTRY) * BITS_PER_NODE;

    uint32_t mask = ~(0x3 << offset); 
    // Invert the mask to clear the bits at the offset
    
    pfa[index] = (pfa[index] & mask) | (value << offset); 
    // Clear the bits at the offset and set the new value
}

int pointer_to_index(void* ptr) {
    char * addr = (char *) ptr;
    return (int) ((addr - (char *) begining) / PAGE_SIZE);
    // Pointer arithmetic done in bytes
}

void* index_to_pointer(int i) {
    return (void* ) ((char *) begining + i * PAGE_SIZE);
    // Pointer arithmetic done in bytes
}

int is_leaf(int i) {
    return (i >= NUM_PAGES && i < 2 * NUM_PAGES ? 1 : 0);
}

int l_ch(int i) {
    return 2 * i; 
}

int r_ch(int i) {
    return 2 * i + 1;
}

int parent(int i) {
    return i / 2;
}

// indexed in the following manner:
// 0th means right-most page
// 1st means second to last 
// ...
static void allocate_page_empty(int p) {
    int node = 2 * NUM_ENTRIES - (p + 1);

    // update leaf
    set(node, FULL);
    
    node = parent(node);

    // update states upwards
    while (node != 0)
    {
        int l_index = l_ch(node);
        int r_index = r_ch(node);

        int l = get(l_index);
        int r = get(r_index);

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

char print_util_state(int s) {
    if (s == 0) return 'E';
    else if (s == 1) return 'P';
    else if (s == 2) return 'F';
    else return 'I';
}

/*
void print_first_k(int k) {
    printf("\n~~~~~~\n");
    for (int i = 0; i != k; i ++) {
        printf("Entry at %d: %c\n", i, print_util_state((int) get(NUM_ENTRIES + i)));
    }
    return;
}
*/

void test() {
    // printf("Before allocation: %c\n", print_util_state(get(1)));

    for (int i = 0; i != NUM_PAGES; i ++) {
        allocate_page();
    }

    // printf("After allocation: %c\n", print_util_state(get(1)));

    for (int i = 0; i != NUM_PAGES; i ++) {
        free_page((void *) ((char *) begining + i * PAGE_SIZE));
    }

    // printf("After deallocation: %c\n", print_util_state(get(1)));
}

void *allocate_page() {
    int node = 1;

    if (get(node) == FULL) return NULL;
    
    // track down leaf
    while (is_leaf(node) != 1)
    {
        int l_index = l_ch(node);
        int l = get(l_index);
        uint32_t l_1 = (l & 0b10) >> 1;
        uint32_t l_2 =  l & 0b01; 
    
        int r_index = r_ch(node);
        int r = get(r_index);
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
   
    // update states upwards
    while (node != 0)
    {
        int l_index = l_ch(node);
        int r_index = r_ch(node);

        int l = get(l_index);
        int r = get(r_index);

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

    return return_ptr;
}

void free_page(void * ptr) {
    int node = pointer_to_index(ptr);
    set(node, EMPTY);

    node = parent(node);
   
    // update states upwards
    while (node != 0)
    {
        int l_index = l_ch(node);
        int r_index = r_ch(node);

        int l = get(l_index);
        int r = get(r_index);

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

void init_pa(uint32_t memory_start, uint32_t memory_size) {
    int kernel_pages = round_up_to_nearest_page_amount(memory_start);
    int pfa_pages = 16; // = #entries * 4B / 4KB
    
    int missing_pages = round_up_to_nearest_page_amount((MAPPED_MEMORY) - memory_size);
    
    // set begining of pfa to be right after end of kernel
    pfa = (uint32_t *) (kernel_pages * PAGE_SIZE);
    
    // zero out all pfa memmory
    for (uint32_t* iter = pfa; iter < pfa + 16 * 1024; iter ++) *iter = 0;
    
    // mark all kernel and pdf pages as used
    for (int i = 0; i != kernel_pages + pfa_pages; i ++) allocate_page();      
    
    // mark all non-existent pages as used
    for (int i = 0; i != missing_pages; i ++) allocate_page_empty(i);

    return;
}

/*
int main() {

    begining = malloc(MAPPED_MEMORY);
    init_pa(begining, MAPPED_MEMORY);

    test();

    return 0;
}   
*/
