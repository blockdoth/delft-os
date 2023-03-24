#ifndef PQ_H
#define PQ_H

#include "types.h"

typedef struct {
    int32_t key;
    void* value;
} key_value_t;

typedef struct {
    key_value_t* start;
    size_t capacity;
    size_t length;
} priority_queue_t;

// Create a new fixed-capacity priority queue.
priority_queue_t new_priority_queue(key_value_t* start, size_t capacity);

// Remove all elements from the priority queue.
// Note that this does not actually delete the data, just sets length.
void clear(priority_queue_t* pq);

// Add a key-value pair to the priority queue.
// Returns `false` if the push succeeds, or `true` if there is no space in the priority queue.
bool push(priority_queue_t* pq, int32_t key, void* value);

// Get and remove the top element from the priority queue.
// If there is no element in the priority queue then
// the key will be 0 and the value pointer will be `NULL`.
key_value_t pop(priority_queue_t* pq);

// Get the top element from the priority queue without modifying it.
// If there is no element in the priority queue then
// the key will be 0 and the value pointer will be `NULL`.
key_value_t peek(priority_queue_t* pq);

// Create a priority queue from an unsorted array of key_value_t structs in O(n) time.
// `length` is the amount of elements to take from the `key_value_array`.
// `capacity` will be the capacity of the new priority queue.
// If the length is greater than the capacity then we return 
// a priority queue with the start pointer equal to `NULL` instead.
priority_queue_t heapify(key_value_t key_value_array[], size_t length, key_value_t* start, size_t capacity);

// Sort an array of integers using a heap-based priority queue.
void heap_sort(int32_t arr[], size_t length);

#endif
