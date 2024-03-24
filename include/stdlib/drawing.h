#ifndef DRAWING_H
#define DRAWING_H

#include <stdint.h>

#define ANSI_FOREGROUND 38
#define ANSI_BACKGROUND 48

void __draw_pixel(const uint32_t x, const uint32_t y, uint32_t col);
void __draw_char(char character, uint32_t foreground, uint32_t background,
                 uint32_t x, uint32_t y);
void draw_string_ansi_pos(const char *string, uint32_t x, uint32_t y);

#endif
