#include "types.h"

typedef struct string {
    char* start;
    uint32_t length;
} string;

// Macro to convert a string literal to a string.
// ===
// ONLY USE WITH STRING LITERALS!
// ===
// If you pass in a `char*` then sizeof() will return 4.
// It would look like your string has length 3.
// In the worst case (when your string is shorter than 3 characters)
// you can accidentally read uninitialized memory.
#define literal_to_string(string_literal) ((string) { .start=string_literal, .length=sizeof(string_literal) - 1 })
