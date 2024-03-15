#include "framebuffer.h"
#include "glyphs.h"
#include "mailbox.h"
#include "physical_allocator.h"
#include "stdlib/cstring.h"
#include "stdlib/format.h"

void temp_newline(vc_state_t *vc_state) {
    vc_state->x_pos = 0;
    vc_state->y_pos += GLYPH_HEIGHT;
}

void draw_logo(vc_state_t *vc_state) {
    temp_newline(vc_state);
    draw_string(vc_state, "Delft OS");
    temp_newline(vc_state);
    for (uint32_t l = 0; l < 60; l++) {
        draw_string(vc_state, (char *)logo[l]);
        temp_newline(vc_state);
    }
}

void draw_pixel(const uint32_t x, const uint32_t y, vc_state_t *vc_state) {
    uint32_t offs = (y * vc_state->pitch / 4) + (x * (vc_state->bit_depth / 8 / 4));
    *((unsigned int*)(vc_state->framebuffer_start + offs)) = 0xFFFFFFFF;
}

void draw_glyph(const unsigned char *glyph, const uint32_t x_offset, const uint32_t y_offset, vc_state_t *vc_state) {
    for (uint32_t x = 0; x < 8; x++) {
        for (uint32_t y = 0; y < 8; y++) {
            if ((glyph[y] >> x) % 2 == 1)
                draw_pixel(x + x_offset, y + y_offset, vc_state);
        }
    }
}

void draw_string(vc_state_t *vc_state, const char *string) {
    uint32_t len = zt_strnlen(string, 255);

    for (uint32_t i = 0; i < len; i++) {
        draw_glyph(font[(unsigned char) (string[i])], vc_state->x_pos, vc_state->y_pos);
        vc_state->x_pos += GLYPH_WIDTH;
        // println("x_pos: {}", F(vc_state.x_pos));
        if (vc_state->x_pos >= (vc_state->width)) {
            vc_state->x_pos = 0;
            vc_state->y_pos += GLYPH_HEIGHT;
        }
    }
}

uint32_t *get_screen_height_width() {

    // request to the mailbox for getting vc memory (tag found in header)
    volatile uint32_t __attribute__((aligned(16))) request[9] = {
        9 * 4, 0, MAILBOX_READ_PHYS_DIMENSION, 0, 0, 0, 0, 0, 0
    };
    uint32_t *buffer = mailbox_property_message((uint32_t *) &request);

    return buffer;
}

void blank_screen() {
    volatile uint32_t __attribute__((aligned(16))) blank_screen_on[] = {
        7 * 4, 0,
        MAILBOX_VC_BLANK_SCREEN, 4, 0, 0x1,
        0
    };
    mailbox_property_message(blank_screen_on);
    volatile uint32_t __attribute__((aligned(16))) blank_screen_off[] = {
        7 * 4, 0,
        MAILBOX_VC_BLANK_SCREEN, 4, 0, 0x0,
        0
    };
    mailbox_property_message(blank_screen_off);
}

uint32_t setup_framebuffer(const vc_setup_options_t *vc_setup_options, vc_state_t *vc_state) {
    // running some tests, basically just for my own sake
    volatile uint32_t __attribute__((aligned(16))) test_physical_display[] = {
        7 * 4, 0,
        MAILBOX_VC_TEST_PHYSICAL_DISPLAY, 8, 0, vc_setup_options->width, vc_setup_options->height,
        0
    };
    uint32_t *buffer = mailbox_property_message((uint32_t *) &test_physical_display);
    uint32_t ret_w = buffer[5];
    uint32_t ret_h = buffer[6];

    if (ret_w == vc_setup_options->width && ret_h == vc_setup_options->height) {
        println("[GRAPHICS] Request resolution CAN be set.");
    } else {
        println("[GRAPHICS] Request resolution CANNOT be set.");
        return 0;
    }


    // set physical height and physical width
    // set virtual height and virtual width <- TODO: figure out what virtual does
    // set pixel order
    // set bit depth // all can be done in one command
    volatile uint32_t __attribute__((aligned(16))) request[] = {
        26 * 4, 0,
        MAILBOX_VC_SET_PHYSICAL_DISPLAY, 8, 0, vc_setup_options->width, vc_setup_options->height,
        // MAILBOX_VC_SET_VIRTUAL_BUFFER, 8, 0, vc_setup_options->width, vc_setup_options->height,
        MAILBOX_VC_SET_DEPTH, 4, 0, vc_setup_options->bit_depth,
        MAILBOX_VC_SET_PIXEL_ORDER, 4, 0, vc_setup_options->pixel_order,
        MAILBOX_VC_ALLOC_FB, 4, 0, PAGE_SIZE, 0, // 4 bytes of padding required -> returned data needs space
        // here the frame buffer must be allocated afterwards, as the operations applied would change
        // the size of the frame buffer, though if they are too large for the frame buffer
        // they will simply be ignored
        0
    };
    // TODO: validate request
    buffer = mailbox_property_message((uint32_t *) &request);

    if (buffer[1] == MAILBOX_RESPONSE_ERR || buffer[1] != MAILBOX_FULL_FLAG) {
        println("Error when message passing to the videocore. Framebuffer not setup.");
        return 0;
    } else
        println("Success in setting up the framebuffer.");

    uint32_t bit_depth_response = buffer[10];
    if (bit_depth_response != vc_setup_options->bit_depth)
        println("Failed to set correct bit depth on display.");

    vc_state->framebuffer_start = (uint32_t *) buffer[18];
    vc_state->framebuffer_size = buffer[19];
    println("start: {} size: {}", F((uint32_t) vc_state->framebuffer_start), F(vc_state->framebuffer_size));

    buffer = get_screen_height_width();
    println("Width: {}, Height: {}", F(buffer[5]), F(buffer[6]));
    vc_state->width = buffer[5];
    vc_state->height = buffer[6];

    // now to get the pitch to correctly print characters
    volatile uint32_t __attribute__((aligned(16))) pitch_req[] = {
        7 * 4, 0,
        MAILBOX_VC_READ_PITCH, 0, 0, 0,
        0
    };
    buffer = mailbox_property_message((uint32_t *) pitch_req);
    vc_state->pitch = buffer[5];

    vc_state->bit_depth = vc_setup_options->bit_depth;
    // NOTE: this should be confirmed by getting the value, instead of just copying


    // setting up the display:
    // write "hello world" as test pattern (for now)
    // look afaik, there already is a buffer - I will use that

    vc_state->x_pos = 0;
    vc_state->y_pos = 0;
    // NOTE: we probably shouldn't do it like this, there is a cursor, but i am not sure how to use it yet

    return 0;
}

