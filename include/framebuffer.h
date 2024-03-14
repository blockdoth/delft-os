#ifndef FRAMEBUFFER_H
#define FRAMEBUFFER_H

// #define READ_VC_MEM 0x00010006
#include <stdint.h>

#define MAILBOX_READ_VC_MEM 0x00010006
#define MAILBOX_VIRTUAL_BUFFER_H_W 0x00040004
#define MAILBOX_READ_PHYS_DIMENSION 0x00040003

#define MAILBOX_VC_SET_DEPTH 0x00048005
#define MAILBOX_VC_SET_PIXEL_ORDER 0x00048006
#define MAILBOX_VC_READ_PITCH 0x00040008

#define MAILBOX_VC_ALLOC_FB 0x00040001

typedef struct vc_state_t {
    uint32_t *framebuffer_start;
    uint32_t framebuffer_size;
    uint32_t pitch;
    uint32_t height;
    uint32_t width;
    uint32_t x_pos;
    uint32_t y_pos;
} vc_state_t;

uint32_t setup_framebuffer();
void draw_pixel(const uint32_t x, const uint32_t y);
void draw_glyph(const unsigned char *glyph, const uint32_t x_offset, const uint32_t y_offset);
void draw_string(const char *string);

#endif
