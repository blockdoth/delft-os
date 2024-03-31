#include "glyphs.h"
#include "hardware/uart.h"
#include "hardware/timer.h"
#include "hardware/interrupt.h"
#include "stdlib/format.h"
#include "mailbox.h"
#include "devicetree.h"
#include "exception.h"
#include "framebuffer.h"
#include "stdlib/drawing.h"
#include "physical_allocator.h"

/**
 * \brief kernel entry point (after boot)
 * \param dtb address of the device tree blob (passed in r0)
 */
[[noreturn, gnu::used]]
void kmain(void *dtb) {
    // QEMU does not pass the DTB address in registers, but instead always
    // places it at a fixed location.  So if the DTB from the registers was 0,
    // it is assumed that QEMU is in use, and its DTB will be loaded instead.
    if (!dtb) dtb = (void *) 0x10000;
    dtb += VIRTUAL_OFFSET;

    uart_init();

    memory_segment_t mem_info;
    if (get_memory_segments(&mem_info) == 1) {
        println("[ERROR]: Failed to get memory");
    } else {
        println("ARM RAM from {}; size= {}", F(mem_info.addr, .base = 16), F(mem_info.size, .base = 16));
    }

    device_info_t devinfo = parse_device_tree(dtb);
    if (devinfo.memory_map_size > 0 && devinfo.parse_error == DT_PARSE_SUCCESS) {
        println(
            "DTB: ARM RAM from 0x{}; size= 0x{}",
            F(devinfo.memory_map[0].addr, .base = 16), F(devinfo.memory_map[0].size, .base = 16)
        );
    }

    // TODO: Define this value (the address of the first unused byte of memory) elsewhere.
    init_pa(0x80108000, mem_info.size);

    init_kern_vector_table();

    enable_interrupts();

    vc_setup_options_t vc_setup_options;
    vc_setup_options.width = 1920;
    vc_setup_options.height = 1080;
    vc_setup_options.pixel_order = PIXEL_ORDER_RGB;
    vc_setup_options.bit_depth = 32;

    if (setup_framebuffer(&vc_setup_options)) {
        // TODO: if this block is entered, the framebuffer was not setup.
    }
    // draw_string_ansi_pos("\033[38;5;123mSomething", 0, 0);
    draw_string_ansi_pos(logo, 0, 0);
    draw_string_ansi_pos("\033[38;5;210m\033[48;5;125mColour is a thing now... - and printing strings relatively normally now", 0, 65 * GLYPH_HEIGHT);

    println("entering loop");
    while (true) {
        println("loop 🔄");
        sleep(1000000);
    }
}
