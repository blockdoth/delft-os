#include "physical_allocator.h"

#define INFO_PER_SLICE 256 // 4096 / 16 bytes

typedef struct {
    uint32_t unused: 32;
} page_info_t;

union memory_slice_t;
 
typedef struct memory_slice_info_t {
    page_info_t info;
    struct memory_slice_info_t* prev;
    struct memory_slice_info_t* next;
    union memory_slice_t* slice;
} memory_slice_info_t;

typedef union memory_slice_t {
    page_t page;
    memory_slice_info_t slices_information[INFO_PER_SLICE];
} memory_slice_t;

typedef struct {
    memory_slice_info_t* allocated;
    memory_slice_info_t* available;
    uint32_t start;
} physical_allocator_t;

void push_to_ll(memory_slice_info_t** head, memory_slice_info_t* entry);
memory_slice_info_t* pop_ll(memory_slice_info_t** head);
// void remove_from_ll(memory_slice_info_t**head, memory_slice_info_t* entry); TODO

physical_allocator_t allocator;

void init_pa(uint32_t memory_start, uint32_t memory_size) {
    memory_slice_t* info_slice = (memory_slice_t*)memory_start;

    memory_slice_info_t* first_entry = &info_slice->slices_information[0];
    first_entry->slice = info_slice;

    allocator = (physical_allocator_t) {
        .start = memory_start,
        .allocated = first_entry,
        .available = 0
    };

    uint32_t info_index = 1;

    uint32_t next_addr = memory_start + sizeof(memory_slice_t);
    uint32_t addr_end = memory_start + memory_size - 0x4000; // can't map the last 16KiB for some reason

    for (uint32_t addr = next_addr; addr < addr_end; addr += sizeof(memory_slice_t)) {
        memory_slice_t* slice = (memory_slice_t*) addr;

        memory_slice_info_t* info_entry = &info_slice->slices_information[info_index++];
        info_entry->slice = slice;
        push_to_ll(&allocator.available, info_entry);

        if (info_index >= INFO_PER_SLICE) {
            memory_slice_info_t* next_info_slice_info = pop_ll(&allocator.available);
            info_slice = next_info_slice_info->slice;
            push_to_ll(&allocator.allocated, next_info_slice_info);
            info_index = 0;
        }
    }
}
 
page_t* allocate_page() {
    memory_slice_info_t* slice_info = pop_ll(&allocator.available);
    push_to_ll(&allocator.allocated, slice_info);

    page_t* page = &slice_info->slice->page;
    // zero it
    for (uint32_t i = 0; i < 4096; i++) {
        page->data[i] = 0;
    }

    return page;
}


void push_to_ll(memory_slice_info_t** head, memory_slice_info_t* entry) {
    if (*head != 0) {
        memory_slice_info_t* current_head = *head;
        current_head->prev = entry;
        entry->next = current_head;
    }

    *head = entry;
}

memory_slice_info_t* pop_ll(memory_slice_info_t** head) {
    if (*head == 0) {
        return 0;
    }

    memory_slice_info_t* current_head = *head;
    *head = current_head->next;
    (*head)->prev = 0;

    current_head->next = 0;
    current_head->prev = 0;

    return current_head;
}