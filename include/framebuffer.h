#ifndef FRAMEBUFFER_H
#define FRAMEBUFFER_H

// #define READ_VC_MEM 0x00010006
#include <stdint.h>

// These are the tags that can be used to send messages to the mailbox
// and in this case specifically address the VC and framebuffer
// https://github.com/raspberrypi/firmware/wiki/Mailbox-property-interface
// is a very helpful resource
#define MAILBOX_READ_VC_MEM 0x00010006
#define MAILBOX_VIRTUAL_BUFFER_H_W 0x00040004
#define MAILBOX_READ_PHYS_DIMENSION 0x00040003

#define MAILBOX_VC_SET_DEPTH 0x00048005
#define MAILBOX_VC_SET_PIXEL_ORDER 0x00048006
#define MAILBOX_VC_READ_PITCH 0x00040008

#define MAILBOX_VC_ALLOC_FB 0x00040001
#define MAILBOX_VC_SET_PHYSICAL_DISPLAY 0x00048003
#define MAILBOX_VC_SET_VIRTUAL_BUFFER 0x00048004

#define MAILBOX_VC_GET_VIRTUALOFFSET 0x00040009

#define MAILBOX_VC_TEST_PHYSICAL_DISPLAY 0x00044003
#define MAILBOX_VC_BLANK_SCREEN 0x00040002


enum pixel_order {
    PIXEL_ORDER_BGR = 0x0,
    PIXEL_ORDER_RGB = 0x1
};

/*
* A type to define the setup of the framebuffer after boot, very basic
* we just want a screen to be made with some resolution and decent colours
* See GitLab wiki for more
*/
typedef struct vc_setup_options_t {
    uint32_t height;
    uint32_t width;

    uint32_t bit_depth;
    enum pixel_order pixel_order;
    uint32_t alpha_mode;

    uint32_t overscan; // idk what this is yet

    uint32_t cursor_width;
    uint32_t cursor_height;
    uint32_t pointer_to_pixels;
    uint32_t hotspot_X;
    uint32_t hotspot_Y;

    uint32_t enable_cursor;
    uint32_t cursor_x;
    uint32_t cursor_y;
    uint32_t cursor_flags;
} vc_setup_options_t;

/*
* A type to define the current state of the videocore based on what we have
* very simple right now - may be reworked as it's not perfect
* See GitLab wiki for more
*/
typedef struct vc_state_t {
    uint32_t *framebuffer_start;
    uint32_t framebuffer_size;

    uint32_t pitch;
    uint32_t height;
    uint32_t width;

    uint32_t x_pos;
    uint32_t y_pos;

    uint32_t bit_depth;
    uint32_t pixel_order;
    uint32_t alpha_mode;

} vc_state_t;

extern vc_state_t vc_state;

/*
* A type to easily pass around resolutions, especially used in get_screen_height_width
* See GitLab wiki for more
*/
typedef struct resolution_t {
    uint32_t height;
    uint32_t width;

} resolution_t;

/*
* Method to setup the framebuffer with the given options.
* See GitLab Wiki for options and more
*/
uint32_t setup_framebuffer(const vc_setup_options_t *vc_setup_options);

void blank_screen();

#endif
