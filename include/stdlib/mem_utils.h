#ifndef MEM_UTILS_H
#define MEM_UTILS_H

#include "types.h"

// Swap the endianness of a 32-bit value
uint32_t swap_endianness(uint32_t num);

// Align an address to a given boundary
// boundary should be a power of 2, otherwise the function result is incorrect
void *align_address_pow2(void *ptr, uint32_t boundary);


/**
 * Toggle a bit in memory (non-atomic)
 * @param nr the bit to change (0-63)
 * @param addr the address to start from
 */
inline void __change_bit(uint64_t nr, volatile void *addr) {
    int *m = (int *) addr + (nr >> 5);
    *m ^= 1 << (nr & 31);
}

#endif
