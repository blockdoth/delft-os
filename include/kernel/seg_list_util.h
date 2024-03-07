#define MIN_SIZE 16
// Minimum size for a memory block
#define MAX_SIZE (1 << 30)
// Maximum size for a memory block
#define MAX_ORDER 15
// Maximum order of a memory block (log_2(MAX_SIZE / MIN_SIZE))

#define LEFT 1
#define RIGHT 2

#define NULL ((void *) 0)

typedef struct seg_block {
    int order;
    struct seg_block *next;
} seg_block;

int get_header_size();
seg_block *get_previous_block(const seg_block *block, const seg_block **free_list);
int left_or_right(const seg_block *block, const seg_block *heap_begining);
int log_2(int n);
int next_power_of_two(int n);
void add_block(const seg_block *block, const seg_block **free_list);
seg_block *split_block(const seg_block *block);
seg_block *merge_blocks(const seg_block *block, const seg_block *heap_begining, const seg_block **free_list);
void print_free_list(const seg_block **free_list);
void remove_block(const seg_block *block, const seg_block **free_list);
