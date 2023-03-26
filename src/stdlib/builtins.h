#ifndef BUILTINS_H
#define BUILTINS_H

#include "types.h"

void __aeabi_memcpy(void* dest, const void* src, size_t n);
void __aeabi_memcpy4(void* dest, const void* src, size_t n);

void __aeabi_memclr8(void* dst, size_t n);


// TODO add other builtins here

#endif
