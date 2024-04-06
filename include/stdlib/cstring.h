#ifndef CSTRING_H
#define CSTRING_H

#include "types.h"

// strnlen for zero terminated strings
// will return string size of at most `n` bytes without zero terminator
size_t zt_strnlen(const char* str, size_t n);

// Check if 2 zero terminated strings match up to length `n`
// will return 0 if strings up to length `n` are matching
// will return 1 in all other cases
uint8_t zt_strnmatch(const char* s1, const char* s2, size_t n);

/*
* Array (of chars) to int 32
* Very basic
* If the conversion is not valid it may return 0
*/
int32_t antoi32(const char *string, const uint32_t max_len);

#endif
