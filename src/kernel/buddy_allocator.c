#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

#define BITS_IN_BYTE 8
#define BITS_IN_KBYTE 1024 * BITS_IN_BYTE
#define BITS_IN_MBYTE 1024 * BITS_IN_KBYTE

// #define MAPPED_MEMORY (512 * KBYTES_IN_MBYTE * BYTES_IN_KBYTE * BITS_IN_BYTE) // 512 MiB
// #define PAGE_SIZE (4 * BYTES_IN_KBYTE * BITS_IN_BYTE) // 4 KiB
#define MAPPED_MEMORY 4294967296
#define PAGE_SIZE 32768

#define NUM_PAGES (MAPPED_MEMORY / PAGE_SIZE) * 2

#define BITS_PER_PAGE 2
#define ENTRY_SIZE sizeof(uint32_t) * BITS_IN_BYTE
#define PAGES_PER_ENTRY (ENTRY_SIZE / BITS_PER_PAGE)

#define NUM_ENTRIES (NUM_PAGES / PAGES_PER_ENTRY)

#define EMPTY 0
#define PARTIAL 1
#define FULL 2
#define INVALID 3

void* begining;

uint32_t pfa[NUM_ENTRIES]; 

// Get the k-th 2-bit tuple from the array
uint32_t get(uint32_t k) {
    uint32_t index = k / 16;
    uint32_t offset = k % 16 * 2;
    return (pfa[index] >> offset) & 0x3; // 0x3 is the bit mask for 2 bits (0b11)
}

// Set the k-th 2-bit tuple in the array
void set(uint32_t k, uint32_t value) {
    uint32_t index = k / PAGES_PER_ENTRY;
    uint32_t offset = k % PAGES_PER_ENTRY * BITS_PER_PAGE;
    uint32_t mask = ~(0x3 << offset); // Invert the mask to clear the bits at the offset
    pfa[index] = (pfa[index] & mask) | (value << offset); // Clear the bits at the offset and set the new value
}

// Pointer to index
uintptr_t pointer_to_index(void* ptr) {
    uintptr_t addr = (uintptr_t) ptr;
    return (addr - (uintptr_t) begining) / PAGE_SIZE;
}

// Index to Pointer
void* index_to_pointer(int i) {
    return (void* ) ((uintptr_t) begining + i * PAGE_SIZE);
}

int is_leaf(int i) {
    return (i >= NUM_ENTRIES && i < 2 * NUM_ENTRIES ? 1 : 0);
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

void *allocate() {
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

        // if (l == PARTIAL) printf("KUYRVI I BELO\n");

        if (!r_1 && l_1 && !l_2 ||
            !r_1 && r_2 && !l_2) {
            // take right child
            node = r_index;
            // printf("KURVI BELO\n");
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
        // printf("node: %d\n", node);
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

void dealloc(void * ptr) {
    int node = pointer_to_index(ptr);
    set(node, EMPTY);

    node = parent(node);
   
    // update states upwards
    while (node != 0)
    {
        // printf("node: %d\n", node);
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

void print_first_k(int k) {
    printf("\n~~~~~~\n");
    for (int i = 0; i != k; i ++) {
        printf("Entry at %d: %c\n", i, print_util_state((int) get(NUM_ENTRIES + i)));
    }
    return;
}

int main() {

    begining = malloc(MAPPED_MEMORY / 8);
    printf("%p\n", begining);


    print_first_k(5);

    printf("%p\n", allocate());
    void *p_2 = allocate();
    printf("%p\n", p_2);
    printf("%p\n", allocate());
    printf("%p\n", allocate());
    printf("%p\n", allocate());

    print_first_k(5);

    dealloc(p_2);

    print_first_k(5);

    printf("%p\n", allocate());

    print_first_k(5);

    return 0;
}   
