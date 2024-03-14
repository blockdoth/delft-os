#include "stdlib/mem_utils.h"

uint32_t swap_endianness(uint32_t num) {
    // Compiler will optimize this to the single instruction `rev`
    // ReSharper disable CppJoinDeclarationAndAssignment
    uint32_t b0, b1, b2, b3;
    b0 = (num & 0x000000ff) << 24u;
    b1 = (num & 0x0000ff00) << 8u;
    b2 = (num & 0x00ff0000) >> 8u;
    b3 = (num & 0xff000000) >> 24u;
    return b0 | b1 | b2 | b3;
}

void *align_address_pow2(void *ptr, uint32_t boundary) {
    /*
     * The function works as follows:
     * we have our ptr, and our preferred boundary
     * first we make ptr shoot over our preferred boundary by adding (boundary - 1) to it
     * the (-1) is required if ptr is already aligned, since then we would want to return to pointer itself, and not the next aligned location (i.e 16 + 4 would be 20)
     * Then we round down to the nearest boundary by zeroing the last log2(boundary) bits
     * -boundary does exactly this, it yields a number with a bunch of 1s followed by log2(boundary) 0s in the LSB positions
     */
    return (void *) (-boundary & (uint32_t) ptr + boundary - 1);
}
