#include "framebuffer.h"
#include "mailbox.h"
#include "physical_allocator.h"
#include "stdlib/format.h"

vc_state_t vc_state;

// Message to read physical display dimensions
resolution_t get_screen_height_width() {

    // request to the mailbox for getting vc memory (tag found in header)
    [[gnu::aligned(16)]] volatile uint32_t request[9] = {
        9 * 4, 0, MAILBOX_READ_PHYS_DIMENSION, 0, 0, 0, 0, 0, 0
    };
    uint32_t *buffer = mailbox_property_message(request);
    resolution_t res = {
        .height = buffer[6],
        .width = buffer[5]
    };

    return res;
}

// Setup method for the framebuffer with options. More information:
// https://gitlab.ewi.tudelft.nl/cse2430/delft-os/-/wikis/Graphics/Graphics
uint32_t setup_framebuffer(const vc_setup_options_t *vc_setup_options) {

    // Test the physical display with a mailbox message based on the given
    // resolution (in the options)
    [[gnu::aligned(16)]] volatile uint32_t
    display_test_message[] = {
        7 * 4, 0,
        MAILBOX_VC_TEST_PHYSICAL_DISPLAY, 8, 0, vc_setup_options->width, vc_setup_options->height,
        0
    };
    uint32_t *buffer = mailbox_property_message(display_test_message);
    uint32_t ret_w = buffer[5];
    uint32_t ret_h = buffer[6];

    if (ret_w == vc_setup_options->width
        && ret_h == vc_setup_options->height
        && buffer[1] == MAILBOX_FULL_FLAG
    ) {
        println("[GRAPHICS] Request resolution CAN be set.");
    } else {
        println("[GRAPHICS ERROR] Request resolution CANNOT be set.");
        return 0;
    }

    [[gnu::aligned(16)]] volatile uint32_t
    setup_request[] = {
        26 * 4, 0,
        MAILBOX_VC_SET_PHYSICAL_DISPLAY, 8, 0, vc_setup_options->width, vc_setup_options->height,
        MAILBOX_VC_SET_DEPTH, 4, 0, vc_setup_options->bit_depth,
        MAILBOX_VC_SET_PIXEL_ORDER, 4, 0, vc_setup_options->pixel_order,
        MAILBOX_VC_ALLOC_FB, 4, 0, PAGE_SIZE, 0,
        // ^ 4 bytes of padding required -> returned data needs space
        // framebuffer allocation occurs last, as the other operations modify it
        // (though it may not matter in the same message)
        0
    };
    buffer = mailbox_property_message(setup_request);

    if (buffer[1] == MAILBOX_RESPONSE_ERR) {
        println("[GRAPHICS ERROR] Failed to setup framebuffer.");
        return 0;
    } else
        println("[GRAPHICS] Success in setting up the framebuffer.");

    // verify (even with tested before) set height and width
    if (vc_setup_options->width != buffer[5]
        || vc_setup_options->height != buffer[6]) {
        println("[GRAPHICS ERROR] Failure when setting display resolution.");
        return 0;
    }
    else {
        vc_state.width = buffer[5];
        vc_state.height = buffer[6];
    }

    uint32_t bit_depth_response = buffer[10];
    if (bit_depth_response != vc_setup_options->bit_depth) {
        println("[GRAPHICS ERROR] Failed to set correct bit depth on display.");
        return 0;
    }
    else
        vc_state.bit_depth = bit_depth_response;

    vc_state.framebuffer_start = (uint32_t *) buffer[18];
    vc_state.framebuffer_size = buffer[19];

    [[gnu::aligned(16)]] volatile uint32_t
    get_pitch_req[] = {
        7 * 4, 0,
        MAILBOX_VC_READ_PITCH, 0, 0, 0,
        0
    };
    buffer = mailbox_property_message(get_pitch_req);
    if (buffer[1] == MAILBOX_RESPONSE_ERR) {
        println("[GRAPHICS ERROR] Failed to get the pitch of the display.");
        return 0;
    }
    else
        vc_state.pitch = buffer[5];

    return 0;
}

