#ifndef DRAWING_H
#define DRAWING_H

#include <stdint.h>

#define ANSI_FOREGROUND 38
#define ANSI_BACKGROUND 48

/**
* Draw a pixel at x, y with the given col. Col formatting depends on bit_depth
* Assumes that setup_framebuffer was called first to get vc_state
* See GitLab wiki for more
*/
void __draw_pixel(const uint32_t x, const uint32_t y, const uint32_t col);

/**
* Draw a character at x and y of the height GLYPH_HEIGHT and GLYPH_WIDTH with
* the given foreground and background colours. call setup_framebuffer first
* colour format depends on bit_depth
* See GitLab wiki for more
*/
void __draw_char(const char character, const uint32_t foreground, const uint32_t background,
                 const uint32_t x, const uint32_t y);

/**
* Draw a string to the screen at x, y using __draw_char() method. String parsing
* supports \n, \t and ANSI 8 bit colour escape characters.
* See GitLab wiki for more
*/
uint32_t draw_string_ansi_pos(const char *string, const uint32_t x, const uint32_t y);

#endif
