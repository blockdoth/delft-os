#include "framebuffer.h"
#include "mailbox.h"
#include "stdlib/format.h"

vc_state_t vc_state;

void draw_pixel(const uint32_t x, const uint32_t y) {
    int offs = (y * vc_state.pitch) + (x * 4);
    *((unsigned int*)(vc_state.framebuffer_start + offs)) = 0xFFFFFFFF;
}

uint32_t *get_screen_height_width() {

    // request to the mailbox for getting vc memory (tag found in header)
    volatile uint32_t __attribute__((aligned(16))) request[9] = {
        9 * 4, 0, MAILBOX_READ_PHYS_DIMENSION, 0, 0, 0, 0, 0, 0
    };
    uint32_t *buffer = mailbox_property_message((uint32_t *) &request);

    return buffer;
}

void init_blank() {
    // first things first let's allocate a framebuffer
    volatile uint32_t __attribute__((aligned(16))) request[8] = {
        8 * 4, 0,
        MAILBOX_VC_ALLOC_FB, 4, 0, 4096, 0,
        0
    };

    uint32_t *buffer = mailbox_property_message((uint32_t *) &request);
    // [size]0 [code]1 [tag id]2 [size]3 [resp]4 [base]5 [size]6
    vc_state.framebuffer_start = (uint32_t *) buffer[5];
    vc_state.framebuffer_size = buffer[6];


    // the mailbox can handle multiple tags, they are done in theorder of
    // SET and then GET
    // in our case we send the following tags as such:
    // SET_DEPTH, SET_PIXEL_ORDER, GET_PITCH
    // so the format is as follows:
    // [size] [code (0)]
    // tag1: [SET_DEPTH tag id] [val size (4)] [request code (0)] [bits_per_pixel (32)] [padding none]
    // tag2: [SET_PIXEL_ORDER id] [val size (4)] [request code 0] [pixel order (u32) = 1] [padding none]
    // tag3: [read ptich id] [val size 0] [request code 0] [padding (1 u32)]
    // end tag: 0x0
    volatile uint32_t __attribute__((aligned(16))) req[] = {
        15 * 4, 0,
        MAILBOX_VC_SET_DEPTH, 4, 0, 32,
        MAILBOX_VC_SET_PIXEL_ORDER, 4, 0, 1,
        MAILBOX_VC_READ_PITCH, 0, 0, 0,
        0
    };

    buffer = mailbox_property_message(
        (uint32_t *) &req
    );

    if (buffer[1] == MAILBOX_RESPONSE_ERR || buffer[1] != MAILBOX_FULL_FLAG) {
        println("Error when intialising VC");
        return;
    }

    // where in the buffer will the pitch be? Let's work it out
    // [buffer size] [response code] // 2
    // [set depth id] [size] [resp code] [val buff] // 4
    // [set pixel order id] [size] [resp] [val buff] // 4
    // [get ptich id] [size] [resp] [val buff][13]
    // [end]

    vc_state.pitch = buffer[13];
    println("Pitch: {}", F(vc_state.pitch));
}

uint32_t setup_framebuffer() {
    uint32_t *buffer = get_screen_height_width();
    vc_state.width = buffer[5];
    vc_state.height = buffer[6];
    println("Width: {}, Height: {}", F(vc_state.width), F(vc_state.height));

    // setting up the display:
    // get height and width, allocate framebuffer (already exists - it seems to be the "missing" 64MB of memory, set depth (4), set pixel order = 1 (ARGB), get pitch, blank screen
    // write "hello world" as test pattern (for now)
    // look afaik, there already is a buffer - I will use that

    init_blank();

    return 0;
}

