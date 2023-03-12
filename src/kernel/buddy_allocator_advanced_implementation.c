#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#define MIN_SIZE 16 // Minimum size for a memory block
#define MAX_SIZE (1 << 30) // Maximum size for a memory block
#define MAX_ORDER 10 // Maximum order of a memory block (log_2(MAX_SIZE / MIN_SIZE))

typedef struct buddy_block {
    int free; // Flag to indicate if the block is free (1) or not (0)
    int order; // Order of the block
    struct buddy_block* next; // Pointer to the next block in the free list
} buddy_block;

static buddy_block* free_list[MAX_ORDER + 1] = { NULL }; // Array of free lists, one for each order

static int log_2(int n) {
    int c = 0;
    while (n > 1)
    {
        c ++;
        n /= 2;
    }
    return c;
    
}

static int next_power_of_two(int n) {
    return 1 << (int)ceil(log_2(n));
}

void init_free_list() {
    // Initialize all free lists to NULL
    for (int i = 0; i <= MAX_ORDER; i++) {
        free_list[i] = NULL;
    }

    // Add all blocks to the largest free list
    buddy_block* block = (buddy_block*)malloc(MAX_SIZE);
    block->free = 1;
    block->order = MAX_ORDER;
    block->next = free_list[MAX_ORDER];
    free_list[MAX_ORDER] = block;
}

// returns address of buddy
static buddy_block* split_block(buddy_block* block) {
    int new_order = block->order - 1;
    printf("curr_block: %p\n", block);
    buddy_block* buddy = (buddy_block*)((char*)block + (1 << new_order)); // Get the address of the buddy block
    printf("size      :%d\n", 1 << (new_order + log_2(MIN_SIZE)));
    printf("order     :%d\n", new_order);
    printf("buddy     : %p\n", buddy);
    buddy->order = new_order;
    buddy->free = 1;
    buddy->next = free_list[new_order];
    free_list[new_order] = buddy;
    return buddy;
}

void* buddy_alloc(int size) {
    printf("\n\nAllocating a block of size %d\n", size);
    if (size <= 0 || size > MAX_SIZE) {
        printf("Bad size!\n");
        return NULL;
    }
    int order = log_2(next_power_of_two(size) / MIN_SIZE);
    printf("HUYOVRRRR: %d\n", next_power_of_two(size) / MIN_SIZE);
    // 32 / 16 = 2
    // log_2(2) = 1
    if (order > MAX_ORDER) {
        printf("Bad order!\n");
        return NULL;
    }
    buddy_block* block = free_list[order];
    if (block == NULL) { // No free block of the requested order, try to split a larger block
        for (int i = order + 1; i <= MAX_ORDER; i++) {
            block = free_list[i];
            if (block != NULL) {
                break;
            }
        }
        if (block == NULL) { // No free block available, allocation failed
            printf("No free block available!\n");
            return NULL;
        }
        // Split the block recursively until the desired order is reached
        printf("Required order: %d\n~~~~~~~~~~~~~~~~~~~\n\n", order);
        while (block->order > order) {
            printf("Before split: %p\n", block);
            printf("HERE I GO SPLITIN' AGAIN! \n");
            block = split_block(block);
            printf("After  split: %p\n\n", block);
        }
        // Remove the block from the free list
        free_list[order] = block->next;
    }
    else { // Found a free block of the requested order
        free_list[order] = block->next; 
    }
    block->free = 0;
    printf("Allocated: %p\n", (void*)((char*)block + sizeof(buddy_block)));
    printf("Allocated: %p\n", block);
    return (void*)((char*)block + sizeof(buddy_block));
}

static buddy_block* merge_blocks(buddy_block* block) {
    int order = block->order;
    buddy_block* buddy = (buddy_block*)((char*)block - (1 << order ));
    if (buddy->free && buddy->order == order) { // Merge with buddy block if it is also free and of the same order
        free_list[order] = buddy->next;
        if (buddy < block) { // Set the pointer to the lower address block
            block = buddy;
        }
        block->order = order + 1;
        block->free = 1;
        block->next = free_list[block->order];
        free_list[block->order] = block;
        block = merge_blocks(block); // Recursively merge with higher order buddies
    }
    return block;
}

void buddy_free(void* ptr) {
    if (ptr == NULL) {
        return;
    }

    buddy_block* block = (buddy_block*)((char*)ptr - sizeof(buddy_block));
    
    if (block->free) { // Block is already free
        return;
    }
    
    block->free = 1;
    // Merge with buddies recursively until no more merges are possible
    block = merge_blocks(block);
    // Add the merged block to the free list
    block->next = free_list[block->order];
    free_list[block->order] = block;
}    

void print_free_list() {
    printf("Free list:\n");

    for (int i = 0; i <= MAX_ORDER; i++) {
        printf("Order %d: ", i);
        buddy_block* block = free_list[i];

        while (block != NULL) {
            printf("%p ", block);
            block = block->next;
        }
        printf("\n");
    }
}

int main() {
    init_free_list();
    // Allocate memory
    void* p1 = buddy_alloc(32);
    printf("Buddy p1: %p\n", p1);
    void* p2 = buddy_alloc(256);
    printf("Buddy p2: %p\n", p2);
    void* p3 = buddy_alloc(128);
    printf("Buddy p3: %p\n", p3);
    void* p4 = buddy_alloc(256);
    printf("Buddy p4: %p\n", p4);
    void* p5 = buddy_alloc(512);  
    printf("Buddy p5: %p\n", p5);
    // Print free list
    print_free_list();

    // Free memory
    buddy_free(p1);
    buddy_free(p2);
    buddy_free(p3);
    //buddy_free(p4);
    //buddy_free(p5);

    // Print free list
    print_free_list();

    return 0;
}
