#include "types.h"

typedef struct {
    char* start;
    uint32_t length;
} string_t;

// Macro to convert a string literal to a string_t.
#define to_string(string_literal) ((string_t) { .start = string_literal "", .length = sizeof(string_literal) - 1 })
