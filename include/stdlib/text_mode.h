#ifndef TEXT_MODE_H
#define TEXT_MODE_H

#include <stdint.h>

typedef struct text_cursor_t {
    uint32_t height, width, x, y;
} text_cursor_t;

extern text_cursor_t text_cursor;

#endif
