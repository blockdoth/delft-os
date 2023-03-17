#include "pq.h"
#include "format.h"

static inline size_t left_child(size_t index) {
    return 2 * index + 1;
}

static inline size_t right_child(size_t index) {
    return 2 * index + 2;
}

static inline size_t parent(size_t index) {
    return (index - 1) / 2;
}

static void upheap(priority_queue_t* pq, size_t index) {
    if (index == 0) {
        return;
    }
    key_value_t current_kv = pq->start[index];
    key_value_t parent_kv = pq->start[parent(index)];
    // Swap with parent if it is larger and recurse
    if (current_kv.key < parent_kv.key) {
        pq->start[index] = parent_kv;
        pq->start[parent(index)] = current_kv;
        upheap(pq, parent(index));
    }
}

static void downheap(priority_queue_t* pq, size_t index) {
    key_value_t current_kv = pq->start[index];

    size_t smaller_child;
    key_value_t smaller_child_kv;
    bool child_exists = false;

    if (left_child(index) < pq->length) {
        key_value_t left_child_kv = pq->start[left_child(index)];
        smaller_child = left_child(index);
        smaller_child_kv = left_child_kv;
        child_exists = true;
    }

    // If this is true, then left child also exists
    if (right_child(index) < pq->length) {
        key_value_t right_child_kv = pq->start[right_child(index)];
        if (right_child_kv.key < smaller_child_kv.key) {
            smaller_child = right_child(index);
            smaller_child_kv = right_child_kv;
        }
    }

    // Swap with smaller child and recurse
    if (child_exists && smaller_child_kv.key < current_kv.key) {
        pq->start[smaller_child] = current_kv;
        pq->start[index] = smaller_child_kv;
        downheap(pq, smaller_child);
    }
}

priority_queue_t new_priority_queue(key_value_t* start, size_t capacity) {
    return (priority_queue_t) { .start = start, .capacity = capacity, .length = 0 };
}

void clear(priority_queue_t* pq) {
    pq->length = 0;
}

bool push(priority_queue_t* pq, int32_t key, void* value) {
    if (pq->length >= pq->capacity) {
        return true;
    }

    pq->start[pq->length] = (key_value_t){ .key = key, .value = value };
    pq->length++;
    upheap(pq, pq->length - 1);

    return false;
}

key_value_t pop(priority_queue_t* pq) {
    if (pq->length == 0) {
        return (key_value_t) { .value = NULL };
    }

    key_value_t result = pq->start[0];

    pq->length--;
    pq->start[0] = pq->start[pq->length];
    downheap(pq, 0);

    return result;
}

key_value_t peek(priority_queue_t* pq) {
    if (pq->length == 0) {
        return (key_value_t) { .value = NULL };
    }
    return pq->start[0];
}

static void memory_move(key_value_t key_value_array[], size_t length, key_value_t* start, size_t capacity) {
    // in-place 
    if (start == key_value_array) {
        println("[heapify] in-place");
    }

    // back overlap which requires copying back to front
    // src [.....]
    // dst    [.....]
    else if (start > key_value_array &&
        start < key_value_array + length * sizeof(key_value_t)) {
        println("[heapify] back overlap detected!");
        for (size_t i = 0; i < length; i++) {
            start[length - 1 - i] = key_value_array[length - 1 - i];
        }
    }

    else {
        // front overlap
        // src    [.....]
        // dst [.....]
        if (start < key_value_array &&
            start + capacity * sizeof(key_value_t) > key_value_array) {
            println("[heapify] front overlap detected!");
        } else {
            println("[heapify] no overlap, but requires copying");
        }

        // Just copy front to back in both cases
        for (size_t i = 0; i < length; i++) {
            start[i] = key_value_array[i];
        }
    }
}

priority_queue_t heapify(key_value_t key_value_array[], size_t length, key_value_t* start, size_t capacity) {
    // Check there is enough capacity in the priority queue
    if (length > capacity) {
        return (priority_queue_t) {
            .start = NULL,
        };
    }

    memory_move(key_value_array, length, start, capacity);

    priority_queue_t pq = (priority_queue_t){
        .start = start,
        .length = length,
        .capacity = capacity
    };

    // No downheap necessary
    if (length < 2) {
        return pq;
    }

    // Begin from the last non-leaf node
    size_t start_index = parent(length - 1);
    // Iterate upwards in the binary tree
    for (size_t i = 0; i <= start_index; i++) {
        downheap(&pq, start_index - i);
    }

    return pq;
}

void heap_sort(int32_t arr[], size_t length) {
    // Create key-value array where the keys are from the input
    key_value_t mem[length];
    for (size_t i = 0; i < length; i++) {
        mem[i] = (key_value_t){ .key = arr[i] };
    }
    // Create priority queue in-place from the new array
    priority_queue_t pq = heapify(mem, length, mem, length);
    // Pop from the priority queue until it is empty
    for (size_t i = 0; i < length; i++) {
        key_value_t kv = pop(&pq);
        arr[i] = kv.key;
    }
}
