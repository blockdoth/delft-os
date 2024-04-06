#include "framebuffer.h"
#include "glyphs.h"
#include "stdlib/ansi.h"
#include "stdlib/cstring.h"
#include "stdlib/format.h"

extern vc_state_t vc_state;

void __draw_pixel(
    const uint32_t x, const uint32_t y, const uint32_t col
) {
    uint32_t offs = (y * vc_state.pitch / 4) + (x * (vc_state.bit_depth / 8 / 4));
    *((unsigned int*)(vc_state.framebuffer_start + offs)) = col;
}

void __draw_char(
    const char character, const uint32_t foreground, const uint32_t background,
    const uint32_t x, const uint32_t y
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

/**
* Draw a string to the screen, but as request we wanted some colour and it was
* decided to just use the ANSI escape sequences
* Returns the size of the printed string
* TODO: make the bg and fg colour global, or something? I am not entirely sure
* because we are kinda moving into terminal territory here...
* Example ansi 8-bit colour escape sequences:
*   \033[38;5;<FG COLOR>m
*   \033[48;5;<BG COLOR>m
* also, chaining is not a thing here yet - I'm terrible at parsing
*/
uint32_t draw_string_ansi_pos(
    const char *str, const uint32_t x, const uint32_t y
) {
    uint32_t len = zt_strnlen(str, 4096);
    char c;
    bool escaped = false;
    uint32_t fg = VGA_BRIGHT_WHITE;
    uint32_t bg = VGA_BLACK;
    uint32_t choice = 0;
    char colour_code[4];

    uint32_t char_x = 0;
    uint32_t char_y = 0;

    size_t i = 0;

    while (i < len) {
        c = str[i++];

        // if the ESC char is present, enter escape mode
        if (c == '\033')
            escaped = true;

        // if we are escaped, start checking for the escape sequence
        else if (escaped) {
            // make sure the sequence is valid and add relevant info
            // valid sequence: [(3|4)8;5;[0-9]{1,3}m

            if (c != '[') {
                escaped = false;
                continue;
            }

            c = str[i++];
            if (c == '3')
                choice = 3;
            else if (c == '4')
                choice = 4;
            else {
                escaped = false;
                continue;
            }

            char *test_str = "8;5;";
            size_t t = 0;
            for (t = 0; t < 4; t++) {
                c = str[i++];
                if (c != test_str[t]) {
                    escaped = false;
                    break;
                }
            }
            if (!escaped) continue;

            t = 0;
            while (t < 4) {
                c = str[i++];
                if (c >= 48 && c <= 57)
                    colour_code[t++] = c;

                else if (c == 'm') {
                    escaped = false;
                    colour_code[t] = '\0';
                    println("[GRAPHICS] ANSI Colour Code Detected: {}", F(antoi32(colour_code, 3)));

                    if (choice == 3)
                        fg = vga_base_ansi_colours[antoi32(colour_code, 3)];
                    else if (choice == 4)
                        bg = vga_base_ansi_colours[antoi32(colour_code, 3)];
                    break;
                }
            }

            // not valid string - nothing will be set
            if (c != 'm')
                escaped = false;
        }

        // otherwise just parse the string characters as normal
        else {
            if (c == '\n') {
                char_y += GLYPH_HEIGHT;
                char_x = 0;
            }
            else if (c == '\t')
                char_x += GLYPH_WIDTH * 4;
            else {
                __draw_char(c, fg, bg, x + char_x, y + char_y);
                char_x += GLYPH_WIDTH;
            }
        }
    }

    return len;
}

