#include "framebuffer.h"
#include "mailbox.h"
#include "physical_allocator.h"
#include "stdlib/format.h"

vc_state_t vc_state;

// Send a mailbox message to the video core with the tag to read the
// physical dimensions of the display attached
// How exactly to structure tags and messages to the videocore should be
// on the wiki
uint32_t *get_screen_height_width() {

    // request to the mailbox for getting vc memory (tag found in header)
    [[gnu::aligned(16)]] volatile uint32_t  request[9] = {
        9 * 4, 0, MAILBOX_READ_PHYS_DIMENSION, 0, 0, 0, 0, 0, 0
    };
    uint32_t *buffer = mailbox_property_message((uint32_t *) &request);

    return buffer;
}

// TODO: perhaps come up with a DMA solution instead / fix this
void blank_screen() {
    [[gnu::aligned(16)]] volatile uint32_t blank_screen_on[] = {
        7 * 4, 0,
        MAILBOX_VC_BLANK_SCREEN, 4, 0, 0x1,
        0
    };
    mailbox_property_message(blank_screen_on);
    [[gnu::aligned(16)]] volatile uint32_t blank_screen_off[] = {
        7 * 4, 0,
        MAILBOX_VC_BLANK_SCREEN, 4, 0, 0x0,
        0
    };
    mailbox_property_message(blank_screen_off);
}

uint32_t setup_framebuffer(const vc_setup_options_t *vc_setup_options) {

    // running some tests, basically just for my own sake
    [[gnu::aligned(16)]] volatile uint32_t test_physical_display[] = {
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
    [[gnu::aligned(16)]] volatile uint32_t request[] = {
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

    vc_state.framebuffer_start = (uint32_t *) buffer[18];
    vc_state.framebuffer_size = buffer[19];
    println("start: {} size: {}", F((uint32_t) vc_state.framebuffer_start), F(vc_state.framebuffer_size));

    buffer = get_screen_height_width();
    println("Width: {}, Height: {}", F(buffer[5]), F(buffer[6]));
    vc_state.width = buffer[5];
    vc_state.height = buffer[6];

    // now to get the pitch to correctly print characters
    [[gnu::aligned(16)]] volatile uint32_t pitch_req[] = {
        7 * 4, 0,
        MAILBOX_VC_READ_PITCH, 0, 0, 0,
        0
    };
    buffer = mailbox_property_message((uint32_t *) pitch_req);
    vc_state.pitch = buffer[5];

    vc_state.bit_depth = vc_setup_options->bit_depth;
    // NOTE: this should be confirmed by getting the value, instead of just copying


    // setting up the display:
    // write "hello world" as test pattern (for now)
    // look afaik, there already is a buffer - I will use that

    vc_state.x_pos = 0;
    vc_state.y_pos = 0;
    // NOTE: we probably shouldn't do it like this, there is a cursor, but i am not sure how to use it yet

    return 0;
}

