#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <time.h>

#define MIN_SIZE 16 
// Minimum size for a memory block
#define MAX_SIZE (1 << 30) 
// Maximum size for a memory block
#define MAX_ORDER 15
// Maximum order of a memory block (log_2(MAX_SIZE / MIN_SIZE))

#define LEFT 1
#define RIGHT 2

typedef struct seg_block {
    int order; 
    struct seg_block *next; 
} seg_block;

seg_block *heap_begining;

static seg_block *free_list[MAX_ORDER + 1] = { NULL }; 
// Array of free lists, one for each order

static void print_free_list();
static void add_block(seg_block *block);

// Header size in bytes
static int get_header_size() {
    return sizeof(int) + sizeof(seg_block*);
}

static seg_block *get_previous_block(seg_block *block) {
    seg_block *curr = free_list[block->order];
    
    if (curr == block) return NULL;
    // No previous block in free list

    while (curr != NULL)
    {
        if (curr->next == block) return curr;
        // Found previous block
        curr = curr->next;
    }
    return curr;
} 

static int left_or_right(seg_block *block) {
    int order = block->order;
    int offset = ((char *) block - (char *) heap_begining);
    int div = MIN_SIZE << (block->order + 1);
    int rest = offset % div;

    if (rest == 0) {
        return LEFT;
    } else {
        return RIGHT;
    }
}

static int log_2(int n) {
    // Rounds up

    int c = 0;
    double n_ = (double) n;
    while (n_ > 1)
    {
        c ++;
        n_ /= 2;
    }
    return c;
    
}

static int next_power_of_two(int n) {
    // Rounds up

    return 1 << (int)ceil(log_2(n));
}

void init_free_list() {
    // Initializes free list

    // Initialize all free lists to NULL
    for (int i = 0; i <= MAX_ORDER; i++) {
        free_list[i] = NULL;
    }

    // Create block spanning all memory
    // TODO change this to begining of actual heap
    seg_block *block = (seg_block *) malloc(MAX_SIZE);
    heap_begining = block;
    
    block->order = MAX_ORDER;
    //block->next = (void *) 11026900;
    block->next = NULL;

    // Add it to free_list
    add_block(block);
}

void remove_block(seg_block *block) {
    seg_block *curr = free_list[block->order];

    if (curr == block) {
        free_list[block->order] = block->next;
        return;
    }

    // printf("to delete: %p from order [%d]\n", block, block->order);
    while (curr != NULL)
    {
        
        if (curr->next == block) {
            // Delete next block
            seg_block *temp = curr->next->next;
            curr->next->next = NULL;
            curr->next = temp;
            return;
        } else {
            curr = curr->next;
        }
    }
}

static void add_block(seg_block *block) {
    int order = block->order;
    seg_block *curr = free_list[order];
    if (curr == NULL) {
        free_list[order] = block;
        return;
    }
    if (curr->next == NULL) {
        if (curr > block) {
            block->next = curr;
            free_list[order] = block;
            return;
        } else {
            curr->next = block;
            block->next = NULL;
            return;
        }
    }
    if (curr > block) {
        if (curr > block) {
            block->next = curr;
            free_list[order] = block;
            return;
        }
    }
    while (curr != NULL)
    {
        if (curr->next == curr) {
            // printf("6E VI EBA I NOMERATA\n\n");
            exit(1);
        }
        // printf("SALAM\n");
        if (curr->next != NULL) {
            // Check if position is correct. If not, continue
            if (curr->next < block) {
                // Continue
                curr = curr->next;
            } else {
                // Add here
                seg_block *temp = curr->next;
                
                curr->next = block;

                block->next = temp;

                return;
            }
        } else {
            // Add at end of list
            curr->next = block;
            //block->previous = curr;

            return;
        }
    }
}

static seg_block *split_block(seg_block *block) {
// Returns address of buddy
    int new_order = block->order - 1;

    seg_block *buddy = (seg_block *) ((char *)block + (MIN_SIZE << new_order)); 
    // Get the address of the buddy block
    
    buddy->order = new_order;

    block->order = new_order;

    return buddy;
}

void *buddy_alloc(int size) {
    int order = log_2(next_power_of_two(size) / MIN_SIZE);

    // printf("\n\nAllocating a block of size %d and order %d\n", size, order);

    if (size <= 0 || size > MAX_SIZE) {
        // printf("Bad size!\n");
        return NULL;
    }

    if (order > MAX_ORDER) {
        // printf("Bad order!\n");
        return NULL; 
    }

    seg_block *block = free_list[order];

    if (block == NULL) { 
        // No free block of the requested order, try to split a larger block
        for (int i = order + 1; i <= MAX_ORDER; i++) {
            block = free_list[i];
            if (block != NULL) {
                // Found a non-NULL block than can be used to allocate memory
                break;
            }
        }
        
        if (block == NULL) { 
            // No free block available, allocation failed
            return NULL;
        }
        
        seg_block *buddy;
        
        // Split the block until the desired order is reached
        while (block->order > order) {
            // Remove block from FL
            remove_block(block);
            
            // Split block and remember its buddy
            buddy = split_block(block);
            
            // Add buddy to FL
            add_block(buddy);
        }
        remove_block(block);
        // At this point the block that will be used for allocation is in [block]
        // We have not added it to the FL so we don't have to remove it
    }
    else { 
        // Found a free block of the requested order
        // At this point the block that will be used for allocation is in [block]
        remove_block(block);
    }

    // Return block
    return block;
}

static seg_block *merge_blocks(seg_block *block) {
    int order = block->order;

    seg_block *first_block;
    seg_block *second_block;

    // Without loss of generality, if we have the right block, take the left
    if (left_or_right(block) == LEFT) {
        first_block = block;
        second_block = block->next;
    } else {
        // printf("lala\n");
        first_block = get_previous_block(block);
        second_block = block;
    }
    // first_block->next = NULL;
    // second_block->next = NULL;

    // Check if the two blocks can be merged
    if ((char *) second_block - (char *) first_block == (MIN_SIZE << (order))) {
        // Consecutive blocks
        if (left_or_right(first_block) == LEFT &&
            left_or_right(second_block) == RIGHT) {
            // Can be merged
            // printf("krakka\n");
    
            remove_block(first_block);
            remove_block(second_block);

            seg_block *merged_block = first_block;
            merged_block->order = order + 1;
            merged_block->next = NULL;

            add_block(merged_block);

            merge_blocks(merged_block);
        }
    }

    return block;
}

void buddy_free(void *ptr) {
    // printf("Freeing block %p\n", ptr);
    if (ptr == NULL) {
        return;
    }
    seg_block *block = (seg_block *) ((char *)ptr);
    block->next = NULL;

    // print_free_list();
    // printf("Ading block %p\n", block);
    add_block(block);
    // printf("Added it\n");
    // print_free_list();

    // Merge with buddies recursively until no more merges are possible
    block = merge_blocks(block);
    // printf("Merged it\n");
}    

static void print_free_list() {
    printf("Free list:\n");

    for (int i = 0; i <= MAX_ORDER; i++) {
        printf("Order %d: ", i);
        seg_block *block = free_list[i];

        while (block != NULL) {
            printf("%p ", block);
            block = block->next;
        }
        printf("\n");
    }
    printf("\n");
}

void print_bits(void *ptr, int num_bits) {
    long long x =  *((long long *) ptr);

    int b_counter = 0;

    for (int i = num_bits - 1; i >= 0; i --) {
        (x & (((long long) 1) << i)) ? putchar('1') : putchar('0');

        if (++ b_counter % 8 == 0) putchar(' ');
    }
    printf("\n");
}

void test_left_right() {
    init_free_list();
    
    seg_block *b_1 = buddy_alloc(77);
    seg_block *b_2 = buddy_alloc(22);
    seg_block *b_3 = buddy_alloc(120);
    seg_block *b_4 = buddy_alloc(12);
    seg_block *b_5 = buddy_alloc(123);
    seg_block *b_6 = buddy_alloc(12);
    
    print_free_list();
    
    printf("BEGINING OF HEAP: %p\n", heap_begining);

    printf("b1: %p\n", b_1);
    printf("b2: %p\n", b_2);
    printf("b3: %p\n", b_3);
    printf("b4: %p\n", b_4);
    printf("b5: %p\n", b_5);
    printf("b6: %p\n", b_6);
    
    if (left_or_right(b_1) == LEFT) printf("LEFT\n");
    else printf("RIGHT\n");

    if (left_or_right(b_2) == LEFT) printf("LEFT\n");
    else printf("RIGHT\n");
    
    if (left_or_right(b_3) == LEFT) printf("LEFT\n");
    else printf("RIGHT\n");
    
    if (left_or_right(b_4) == LEFT) printf("LEFT\n");
    else printf("RIGHT\n");

    if (left_or_right(b_5) == LEFT) printf("LEFT\n");
    else printf("RIGHT\n");

    if (left_or_right(b_6) == LEFT) printf("LEFT\n");
    else printf("RIGHT\n");
}

void test_alloc_free_big() {
    init_free_list();
    
    // int queries[] = {22, 3, 45, 72, 19, 80, 10, 3, 75, 80, 72, 22, 89, 86, 31, 46, 5, 65, 17, 6, 28, 17, 55, 10, 73, 76, 8, 65, 62, 99, 43, 64, 38, 97, 74, 43, 37, 29, 61, 11, 57, 76, 95, 52, 20, 4, 19, 16, 81, 27, 30, 54, 77, 44, 37, 16, 81, 85, 55, 97, 74, 24, 24, 78, 53, 94, 58, 50, 77, 47, 14, 87, 31, 40, 63, 39, 21, 8, 59, 53, 27, 15, 9, 45, 87, 18, 36, 39, 60, 62, 11, 42, 79, 7, 90, 26, 28, 47, 49, 34, 70, 2, 46, 83, 20, 54, 92, 48, 88, 52, 18, 38, 69, 71, 68, 86, 66, 2, 96, 64, 89, 94, 63, 91, 60, 68, 0, 35, 75, 93, 25, 56, 78, 30, 32, 29, 36, 66, 26, 93, 15, 12, 95, 51, 98, 33, 92, 88, 67, 1, 73, 91, 98, 83, 0, 23, 40, 9, 4, 70, 23, 14, 84, 1, 32, 12, 85, 34, 51, 67, 79, 49, 59, 41, 82, 50, 13, 82, 44, 58, 99, 25, 13, 90, 6, 71, 61, 48, 57, 33, 42, 56, 21, 84, 7, 5, 35, 41, 69, 96};
    // int queries[] = {66, 14, 167, 55, 107, 96, 176, 62, 79, 111, 179, 27, 0, 65, 47, 79, 58, 196, 45, 28, 130, 37, 184, 24, 13, 141, 188, 68, 73, 146, 26, 3, 199, 131, 130, 68, 134, 148, 40, 15, 152, 177, 112, 186, 53, 6, 13, 50, 99, 192, 135, 15, 50, 84, 153, 119, 42, 1, 143, 33, 129, 136, 33, 132, 94, 23, 78, 106, 184, 145, 183, 154, 168, 60, 144, 158, 19, 35, 11, 122, 179, 7, 57, 195, 8, 190, 22, 121, 174, 36, 81, 39, 173, 109, 172, 63, 175, 81, 55, 122, 20, 185, 133, 10, 3, 57, 154, 139, 31, 137, 30, 92, 9, 161, 193, 58, 191, 6, 160, 51, 114, 151, 101, 85, 4, 194, 157, 175, 9, 64, 116, 108, 5, 103, 43, 142, 105, 113, 135, 104, 157, 167, 69, 186, 170, 143, 69, 104, 75, 123, 159, 88, 111, 149, 123, 117, 162, 155, 151, 197, 59, 16, 46, 29, 126, 70, 23, 95, 12, 120, 124, 103, 89, 89, 56, 2, 44, 125, 49, 25, 176, 66, 134, 45, 121, 41, 155, 18, 83, 94, 10, 98, 77, 178, 11, 40, 82, 2, 110, 140, 70, 119, 61, 198, 144, 56, 34, 163, 65, 87, 87, 128, 80, 160, 64, 181, 44, 110, 101, 61, 166, 148, 54, 182, 127, 193, 174, 168, 156, 113, 139, 105, 195, 25, 116, 129, 59, 166, 95, 27, 180, 19, 147, 169, 52, 188, 163, 192, 17, 100, 127, 183, 197, 180, 102, 189, 97, 80, 177, 67, 140, 76, 75, 158, 185, 171, 8, 150, 159, 131, 38, 90, 17, 142, 173, 165, 170, 189, 97, 109, 187, 20, 93, 98, 14, 29, 124, 49, 106, 133, 88, 74, 128, 164, 198, 52, 30, 182, 39, 73, 37, 102, 76, 164, 51, 5, 138, 196, 169, 48, 63, 82, 42, 77, 67, 41, 146, 12, 191, 31, 171, 28, 114, 100, 125, 132, 118, 194, 91, 165, 32, 46, 181, 91, 71, 152, 172, 84, 156, 138, 22, 21, 93, 62, 36, 78, 74, 99, 120, 115, 150, 72, 161, 34, 35, 92, 38, 21, 149, 117, 47, 108, 54, 153, 126, 1, 16, 85, 60, 71, 86, 32, 162, 83, 107, 86, 90, 112, 199, 72, 137, 48, 141, 187, 115, 0, 43, 53, 24, 4, 178, 118, 18, 136, 7, 96, 26, 147, 145, 190};
    int queries[] = {386, 49, 390, 35, 319, 290, 375, 427, 130, 28, 449, 282, 328, 343, 46, 259, 53, 303, 491, 152, 419, 184, 81, 166, 104, 338, 154, 396, 226, 160, 323, 253, 158, 476, 325, 318, 1, 77, 104, 181, 283, 60, 83, 5, 45, 293, 350, 173, 403, 485, 378, 3, 238, 37, 211, 54, 7, 209, 15, 61, 13, 218, 493, 259, 286, 280, 247, 221, 306, 98, 316, 396, 194, 298, 369, 470, 298, 383, 142, 474, 121, 62, 498, 19, 151, 236, 161, 463, 362, 387, 59, 194, 96, 33, 50, 128, 433, 36, 272, 12, 88, 300, 409, 363, 234, 278, 309, 99, 160, 21, 230, 16, 402, 249, 437, 435, 439, 483, 323, 276, 340, 12, 166, 228, 347, 2, 177, 222, 476, 1, 252, 133, 93, 286, 23, 57, 417, 336, 39, 224, 101, 334, 149, 486, 197, 46, 333, 349, 415, 423, 388, 89, 114, 392, 445, 115, 212, 48, 116, 223, 22, 101, 173, 445, 106, 87, 114, 389, 96, 254, 253, 162, 261, 30, 332, 370, 342, 124, 468, 481, 84, 67, 426, 100, 56, 443, 264, 279, 239, 60, 66, 140, 400, 169, 248, 456, 397, 31, 176, 145, 316, 431, 307, 488, 375, 262, 381, 167, 335, 175, 301, 27, 92, 17, 118, 401, 446, 217, 310, 25, 346, 462, 384, 179, 448, 457, 198, 204, 201, 301, 239, 287, 243, 385, 433, 470, 80, 148, 395, 217, 91, 486, 0, 97, 324, 240, 335, 451, 448, 331, 436, 123, 222, 324, 18, 27, 150, 215, 172, 296, 345, 159, 144, 424, 421, 277, 359, 119, 7, 413, 153, 162, 161, 465, 453, 427, 109, 68, 196, 119, 439, 272, 458, 401, 223, 3, 412, 464, 190, 199, 39, 497, 456, 227, 140, 170, 459, 5, 497, 475, 215, 331, 458, 70, 391, 148, 379, 202, 321, 221, 449, 341, 387, 232, 277, 185, 42, 353, 112, 220, 137, 276, 245, 285, 314, 181, 495, 487, 342, 422, 465, 141, 85, 357, 372, 466, 203, 78, 444, 182, 108, 374, 207, 180, 493, 270, 467, 275, 199, 138, 438, 248, 477, 18, 61, 14, 254, 296, 304, 349, 115, 57, 320, 10, 219, 29, 489, 67, 404, 163, 362, 499, 452, 430, 319, 141, 127, 15, 343, 191, 51, 175, 233, 117, 394, 247, 156, 168, 192, 317, 123, 155, 75, 171, 113, 65, 494, 372, 311, 238, 107, 406, 168, 435, 43, 19, 385, 102, 187, 314, 79, 371, 244, 483, 64, 129, 132, 266, 28, 245, 359, 105, 118, 473, 76, 432, 32, 159, 437, 364, 398, 91, 257, 48, 66, 62, 263, 183, 149, 172, 188, 326, 391, 133, 434, 295, 406, 467, 34, 45, 373, 33, 300, 377, 355, 479, 246, 174, 495, 212, 72, 107, 363, 38, 407, 56, 444, 265, 37, 473, 71, 43, 24, 135, 294, 338, 354, 113, 157, 129, 269, 329, 169, 356, 75, 274, 380, 53, 36, 442, 462, 384, 450, 337, 142, 294, 74, 292, 163, 23, 174, 382, 147, 418, 165, 208, 228, 204, 214, 52, 0, 69, 424, 463, 120, 242, 469, 261, 237, 231, 302, 461, 135, 171, 218, 126, 367, 354, 461, 282, 441, 262, 267, 304, 110, 425, 383, 368, 398, 122, 117, 284, 285, 157, 109, 241, 216, 78, 34, 190, 71, 193, 132, 408, 268, 234, 454, 350, 103, 59, 69, 30, 305, 186, 333, 410, 322, 255, 347, 365, 257, 51, 334, 284, 418, 50, 291, 158, 188, 313, 420, 68, 327, 341, 95, 291, 111, 450, 58, 380, 472, 481, 258, 410, 480, 297, 200, 283, 273, 121, 360, 65, 207, 99, 392, 344, 210, 230, 154, 116, 496, 443, 191, 202, 205, 267, 368, 243, 58, 310, 79, 187, 356, 31, 478, 312, 86, 73, 309, 447, 374, 86, 397, 85, 197, 178, 297, 271, 167, 264, 288, 47, 63, 144, 351, 89, 271, 275, 332, 290, 44, 200, 108, 54, 460, 478, 225, 373, 24, 246, 346, 44, 83, 417, 240, 426, 412, 393, 147, 485, 482, 477, 330, 146, 402, 355, 452, 431, 318, 299, 339, 366, 137, 270, 422, 337, 416, 480, 414, 400, 255, 94, 326, 442, 250, 403, 464, 210, 293, 454, 10, 404, 364, 441, 471, 134, 151, 2, 220, 307, 351, 492, 112, 263, 388, 471, 408, 94, 189, 47, 278, 134, 399, 229, 489, 440, 139, 88, 432, 219, 226, 313, 236, 4, 208, 155, 38, 484, 21, 196, 425, 446, 265, 370, 389, 235, 430, 306, 258, 405, 440, 124, 348, 287, 93, 459, 8, 102, 325, 428, 6, 26, 376, 455, 122, 352, 411, 237, 466, 315, 229, 126, 182, 405, 329, 393, 41, 249, 9, 20, 279, 206, 186, 377, 183, 63, 378, 289, 488, 492, 180, 4, 41, 266, 97, 273, 381, 399, 340, 231, 281, 420, 360, 409, 130, 395, 203, 302, 153, 25, 269, 128, 361, 479, 205, 369, 143, 233, 295, 164, 170, 490, 414, 292, 136, 74, 494, 40, 64, 487, 177, 416, 73, 145, 241, 320, 474, 192, 224, 365, 460, 40, 179, 139, 164, 225, 447, 125, 184, 303, 308, 84, 390, 322, 165, 438, 90, 22, 55, 457, 256, 198, 87, 260, 11, 131, 242, 421, 92, 411, 330, 312, 185, 127, 232, 206, 156, 26, 308, 311, 8, 82, 131, 371, 209, 413, 138, 429, 80, 110, 244, 136, 455, 111, 20, 317, 469, 407, 280, 288, 321, 211, 281, 55, 17, 52, 415, 213, 453, 475, 77, 11, 189, 76, 429, 103, 274, 251, 366, 35, 339, 491, 13, 143, 353, 195, 434, 90, 98, 315, 367, 299, 260, 386, 235, 382, 81, 490, 14, 6, 106, 358, 125, 358, 268, 499, 100, 348, 72, 42, 70, 216, 394, 201, 289, 482, 345, 150, 328, 214, 256, 120, 472, 32, 361, 344, 95, 178, 357, 16, 195, 29, 336, 251, 376, 105, 152, 252, 82, 428, 49, 146, 498, 496, 419, 423, 176, 352, 193, 227, 305, 250, 9, 327, 213, 379, 436, 468, 451, 484};

    int *status = calloc(500, sizeof(int));

    seg_block **pointers = calloc(500, sizeof(seg_block *));

    for (int i = 0; i != 1000; i ++) {
        int q = queries[i];
        if (status[q] == 0) {
            // allocate
            pointers[q] = buddy_alloc(MIN_SIZE << (rand() % 5));
            status[q] = 1;

        } else {
            // free
            buddy_free(pointers[q]);

        }
        // print_free_list();
    }

    print_free_list();
}

void test_alloc_free() {
    init_free_list();
    
    seg_block *b_1 = buddy_alloc(77);
    seg_block *b_2 = buddy_alloc(22);
    seg_block *b_3 = buddy_alloc(120);
    buddy_free(b_1);
    seg_block *b_4 = buddy_alloc(12);
    buddy_free(b_3);
    buddy_free(b_4);
    seg_block *b_5 = buddy_alloc(123);
    buddy_free(b_2);
    seg_block *b_6 = buddy_alloc(12);
    
    print_free_list();
    
    printf("BEGINING OF HEAP: %p\n", heap_begining);

    printf("b1: %p\n", b_1);
    printf("b2: %p\n", b_2);
    printf("b3: %p\n", b_3);
    printf("b4: %p\n", b_4);
    printf("b5: %p\n", b_5);
    printf("b6: %p\n", b_6);
/*
    buddy_free(b_1);
    print_free_list();
    
    buddy_free(b_2);
    print_free_list();
    
    buddy_free(b_3);
    print_free_list();
    
    buddy_free(b_4);
    print_free_list();
*/  
    buddy_free(b_5);
    print_free_list();
    
    buddy_free(b_6);
    print_free_list();
}

int main() {
    test_alloc_free_big();
    // test_alloc_free();

    return 0;
}