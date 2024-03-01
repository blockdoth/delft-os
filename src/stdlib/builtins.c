#include "builtins.h"
#include "stdlib/types.h"

__attribute__((used))
__attribute__((no_builtin))
void __aeabi_memcpy(void *dst, void const *src, size_t n) {
    uint8_t *dp = dst;
    uint8_t const *sp = src;
    for (size_t i = 0; i < n; i += 1) dp[i] = sp[i];
}

__attribute__((used))
__attribute__((no_builtin))
void __aeabi_memcpy4(void* dst, const void* src, size_t n) {
    __aeabi_memcpy(dst, src, n);
}

__attribute__((used))
__attribute__((no_builtin))
void __aeabi_memclr(void *dst, size_t n) {
    uint8_t *dp = dst;
    for (size_t i = 0; i < n; i += 1) dp[i] = 0;
}

__attribute__((used))
__attribute__((no_builtin))
void __aeabi_memclr8(void *dst, size_t n) {
    __aeabi_memclr(dst, n);
}
