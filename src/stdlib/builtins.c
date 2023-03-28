#include "builtins.h"
#include "types.h"

__attribute__((used))
void __aeabi_memcpy(void* dest, const void* src, size_t n) {
    uint8_t* src_bytes = (uint8_t*)src;
    uint8_t* dest_bytes = (uint8_t*)dest;

    for (size_t i = 0; i < n; i++) {
        dest_bytes[i] = src_bytes[i];
    }
}

// TODO maybe use the fact that we can assume pointers are 4-byte aligned?
__attribute__((used))
void __aeabi_memcpy4(void* dest, const void* src, size_t n) {
    __aeabi_memcpy(dest, src, n);
}

// This mimics https://elixir.bootlin.com/glibc/latest/source/sysdeps/arm/aeabi_memclr.c
__attribute__((used))
void __aeabi_memclr(void* dst, size_t n) {
    while (n--) {
        *(char*)dst++ = 0;
    }
}

__attribute__((used))
void __aeabi_memclr8(void* dst, size_t n) {
    __aeabi_memclr(dst, n);
}
