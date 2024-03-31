#include "builtins.h"

#include "stdlib/types.h"

[[gnu::used, clang::no_builtin]]
void *memcpy(void *dst, const void *src, size_t len) {
    uint8_t *dp = dst;
    const uint8_t *sp = src;
    while (len--) *dp++ = *sp++;
    return dst;
}

[[gnu::used, clang::no_builtin]]
void *memset(void *dst, int c, size_t len) {
    uint8_t *dp = dst;
    while (len--) *dp++ = c;
    return dst;
}

[[gnu::used, clang::no_builtin]]

// EABI functions

[[gnu::used, clang::no_builtin]]
void __aeabi_memcpy(void *dst, const void *src, size_t n) {
    memcpy(dst, src, n);
}

[[gnu::used, clang::no_builtin]]
void __aeabi_memcpy4(void *dst, const void *src, size_t n) {
    __aeabi_memcpy(dst, src, n);
}

[[gnu::used, clang::no_builtin]]
void __aeabi_memset(void *dst, size_t n, int c) {
    memset(dst, c, n);
}

[[gnu::used, clang::no_builtin]]
void __aeabi_memset8(void *dst, size_t n, int c) {
    __aeabi_memset(dst, n, c);
}

[[gnu::used, clang::no_builtin]]
void __aeabi_memclr(void *dst, size_t n) {
    uint8_t *dp = dst;
    for (size_t i = 0; i < n; i += 1) dp[i] = 0;
}

[[gnu::used, clang::no_builtin]]
void __aeabi_memclr8(void *dst, size_t n) {
    __aeabi_memclr(dst, n);
}

[[gnu::used, clang::no_builtin]]
void __aeabi_memclr4(void *dst, size_t n) {
    __aeabi_memclr(dst, n);
}
