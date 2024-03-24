#include "stdlib/cstring.h"

size_t zt_strnlen(const char *str, size_t n) {
    size_t count = 0;
    ++n;
    while (*str++ != '\0' && --n != 0) ++count;
    return count;
}

uint8_t zt_strnmatch(const char *s1, const char *s2, size_t n) {
    ++n;
    while (--n != 0 && *s1++ == *s2++);
    return n == 0 ? 0 : 1;
}

/*
* Array (of chars) to int 32
* Very basic
* If the conversion is not valid it may return 0
*/
int32_t antoi32(const char *string, const uint32_t max_len) {
    uint32_t len = zt_strnlen(string, max_len);
    int32_t result = 0;
    bool negative = false;
    char c;

    for (uint32_t i = 0; i < len; i++) {
        c = string[i];
        // check if the number is negative
        if (i == 0 && c == '-')
            negative = true;
        // character is between the chars 0 - 9
        else if (c >= 48 && c <= 57) {
            result *= 10;
            result += (int32_t) (c - 48);
        }
        // invalid character, and therefore invalid conversion
        else {
            return 0;
        }
    }

    if (negative)
        result = -result;

    return result;
}
