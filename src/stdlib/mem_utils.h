#ifndef H_MEM_UTILS
#define H_MEM_UTILS

#include "types.h"

// Swap the endianness of a 32-bit value
uint32_t swap_endianness(uint32_t num);

// Align an address to a given boundary
// boundary should be a power of 2, otherwise the function result is incorrect
void* align_address_pow2(void* ptr, uint32_t boundary);

#endif
