#ifndef STRING_H
#define STRING_H

#include "types.h"

typedef struct {
    char* start;
    size_t length;
} string_t;

// Macro to convert a string literal to a string_t.
#define to_string(string_literal) ((string_t) { .start = string_literal "", .length = sizeof(string_literal) - 1 })

#endif
