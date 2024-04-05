#ifndef STRING_H
#define STRING_H

#include "types.h"

// https://gcc.gnu.org/onlinedocs/gcc-4.8.5/cpp/Stringification.html
#define xstr(s) str(s)
#define str(s) #s

typedef struct {
    char* start;
    size_t length;
} string_t;

// Macro to convert a string literal to a string_t.
#define to_string(string_literal) ((string_t) { .start = string_literal "", .length = sizeof(string_literal) - 1 })

#endif
