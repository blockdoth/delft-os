#include "seg_list_util.h"

int get_header_size() {
    // Header size in bytes
    return sizeof(int) + sizeof(seg_block*);
}

seg_block *get_previous_block(const seg_block *block, const seg_block **free_list) {
    seg_block *curr = free_list[block->order];

    if (curr == block) return nullptr;
    // No previous block in free list

    while (curr != nullptr)
    {
        if (curr->next == block) return curr;
        // Found previous block
        curr = curr->next;
    }
    return curr;
}

static int i_mod(int divident, int devisor) {
    while (divident >= 0) {
        divident -= devisor;
    }
    return divident + devisor;
}

int left_or_right(const seg_block *block, const seg_block *heap_begining) {
    int order = block->order;
    int offset = ((char *) block - (char *) heap_begining);
    int div = MIN_SIZE << (order + 1);
    int rest = i_mod(offset, div);

    if (rest == 0) {
        return LEFT;
    } else {
        return RIGHT;
    }
}

int log_2(int n) {
    int z = n;
    int result = 0;
    while (z >= 1) {
        z >>= 1;
        result++;
    }
    return (1 << (result - 1)) == n ? result - 1 : result;
}

int next_power_of_two(int n) {
    // Rounds up

    return 1 << log_2(n);
}

void add_block(const seg_block *block, const seg_block **free_list) {
    int order = block->order;
    block->next = nullptr;
    seg_block *curr = free_list[order];
    if (curr == nullptr) {
        free_list[order] = block;
        return;
    }
    if (curr->next == nullptr) {
        if (curr > block) {
            block->next = curr;
            free_list[order] = block;
            return;
        } else {
            curr->next = block;
            block->next = nullptr;
            return;
        }
    }
    if (curr > block) {
        block->next = curr;
        free_list[order] = block;
        return;
    }
    while (curr != nullptr)
    {
        if (curr->next != nullptr) {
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

            return;
        }
    }
}

void remove_block(const seg_block *block, const seg_block **free_list) {
    seg_block *curr = free_list[block->order];

    if (curr == block) {
        free_list[block->order] = block->next;
        return;
    }

    while (curr != nullptr)
    {

        if (curr->next == block) {
            // Delete next block
            seg_block *temp = curr->next->next;
            curr->next->next = nullptr;
            curr->next = temp;
            return;
        } else {
            curr = curr->next;
        }
    }
}

seg_block *split_block(const seg_block *block) {
// Returns address of buddy
    int new_order = block->order - 1;

    seg_block *buddy = (seg_block *) ((char *)block + (MIN_SIZE << new_order));
    // Get the address of the buddy block

    buddy->order = new_order;
    buddy->next = nullptr;

    block->order = new_order;

    return buddy;
}

seg_block *merge_blocks(const seg_block *block, const seg_block *heap_begining, const seg_block **free_list) {
    int order = block->order;

    seg_block *first_block;
    seg_block *second_block;

    // Without loss of generality, if we have the right block, take the left
    if (left_or_right(block, heap_begining) == LEFT) {
        first_block = block;
        second_block = block->next;
    } else {
        // printf("lala\n");
        first_block = get_previous_block(block, free_list);
        second_block = block;
    }

    if (first_block == nullptr ||
        second_block == nullptr) {
            return nullptr;
        }
    // first_block->next = nullptr;
    // second_block->next = nullptr;

    // Check if the two blocks can be merged
    if ((char *) second_block - (char *) first_block == (MIN_SIZE << (order))) {
        // Consecutive blocks
        if (left_or_right(first_block, heap_begining) == LEFT &&
            left_or_right(second_block, heap_begining) == RIGHT) {
            // Can be merged
            // printf("krakka\n");

            remove_block(first_block, free_list);
            remove_block(second_block, free_list);

            seg_block *merged_block = first_block;
            merged_block->order = order + 1;
            merged_block->next = nullptr;

            add_block(merged_block, free_list);

            merge_blocks(merged_block, heap_begining, free_list);
        }
    }

    return block;
}

/*
void print_free_list(seg_block **free_list) {
    printf("Free list:\n");

    for (int i = 0; i <= MAX_ORDER; i++) {
        printf("Order %d: ", i);
        seg_block *block = free_list[i];

        while (block != nullptr) {
            printf("%p ", block);
            block = block->next;
        }
        printf("\n");
    }
    printf("\n");
}
*/
