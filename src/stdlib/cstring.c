#include "stdlib/cstring.h"

size_t zt_strnlen(char *str, size_t n) {
    size_t count = 0;
    ++n;
    while (*str++ != '\0' && --n != 0) ++count;
    return count;
}

uint8_t zt_strnmatch(char *s1, char *s2, size_t n) {
    ++n;
    while (--n != 0 && *s1++ == *s2++);
    return n == 0 ? 0 : 1;
}
