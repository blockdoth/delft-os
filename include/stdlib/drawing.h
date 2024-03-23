#ifndef DRAWING_H
#define DRAWING_H

#include <stdint.h>

#define ANSI_FOREGROUND 38
#define ANSI_BACKGROUND 48

void draw_string_pos(const char *string);
void draw_string_ansi_pos(const char *string, uint32_t x, uint32_t y);

#endif
