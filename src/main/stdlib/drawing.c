#include "framebuffer.h"
#include "glyphs.h"
#include "stdlib/ansi.h"
#include "stdlib/cstring.h"
#include "stdlib/format.h"

extern vc_state_t vc_state;

static void __draw_pixel(
    const uint32_t x, const uint32_t y, uint32_t col
) {
    uint32_t offs = (y * vc_state.pitch / 4) + (x * (vc_state.bit_depth / 8 / 4));
    *((unsigned int*)(vc_state.framebuffer_start + offs)) = col;
}

static void __draw_char(
    char character, uint32_t foreground, uint32_t background,
    uint32_t x, uint32_t y
) {
    for (uint32_t pix_x = 0; pix_x < 8; pix_x++) {
        for (uint32_t pix_y = 0; pix_y < 8; pix_y++) {
            if (((font[(unsigned char) (character)][pix_y]) >> pix_x) % 2 == 1)
                __draw_pixel(pix_x + x, pix_y + y, foreground);
            else
                __draw_pixel(pix_x + x, pix_y + y, background);
        }
    }
}

// static void __draw_string(
    // string_t string, uint32_t foreground, uint32_t background,
    // uint32_t x, uint32_t y
// ) {
//
// }

/**
* Draw a string to the screen, there is no parsing for ansi characters
*/
void draw_string_pos(const char *string, uint32_t x, uint32_t y) {
    uint32_t len = zt_strnlen(string, 1024);
    uint32_t y_offset = y;
    uint32_t x_offset = x;

    for (uint32_t i = 0; i < len; i++) {
        if (string[i] == '\n') {
            y_offset++;
            x_offset = 0;
        }
        else {
            __draw_char(
                string[i], VGA_BRIGHT_WHITE, VGA_BLACK,
                x + (x_offset * GLYPH_WIDTH), y_offset * GLYPH_HEIGHT
            );
            x_offset++;
        }
    }
}

/**
* Draw a string to the screen, but as request we wanted some colour and it was decided to just use the ANSI escape sequences
*/
void draw_string_ansi_pos(
    const char *string, uint32_t x, uint32_t y
) {
    uint32_t len = zt_strnlen(string, 1024);
    unsigned char c;
    uint8_t escaped = x + y;
    // uint32_t fg = VGA_BRIGHT_WHITE;
    // uint32_t bg = VGA_BLACK;
    uint32_t a = 0;
    // char ansi_col[32];

    for (uint32_t i = 0; i < len; i++) {
        c = string[i];
        if (c == '\033') {
            escaped = 1;
        }
        else if (escaped) {
            if (
                c == '[' || (c >= 48 && c <= 57) || c == ';'
            ) {
                if (c == ';')
                    a++;
                if (a == 2) {

                }
            }
        }
        else if (c == 'm') {
            escaped = 0;
        }
        else {

        }
    }
}

