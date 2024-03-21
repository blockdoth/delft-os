#include "hardware/uart.h"
#include "hardware/timer.h"
#include "hardware/interrupt.h"
#include "stdlib/format.h"
#include "mailbox.h"
#include "page.h"
#include "devicetree.h"
#include "exception.h"
#include "linker.h"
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
    if (dtb == nullptr) dtb = (void *) 0x10000;
    dtb += VIRTUAL_OFFSET;

    uart_init();

    memory_segment_t mem_info;
    if (get_memory_segments(&mem_info) == 1) {
        println("[ERROR]: Failed to get memory");
    } else {
        println(
            "bss_end: 0x{}\nARM RAM from 0x{}; size = 0x{}",
            F((uint32_t)&bss_end, .base = 16), F(mem_info.addr, .base = 16), F(mem_info.size, .base = 16)
        );
    }

    device_info_t devinfo = parse_device_tree(dtb);
    if (devinfo.memory_map_size > 0 && devinfo.parse_error == DT_PARSE_SUCCESS) {
        println(
            "DTB: ARM RAM from 0x{}; size= 0x{}",
            F(devinfo.memory_map[0].addr, .base = 16), F(devinfo.memory_map[0].size, .base = 16)
        );
    }

    // TODO: Define this value (the address of the first unused byte of memory) elsewhere.
    init_pa(MEMORY_START, mem_info.size);
    volatile uint32_t *vec_addr = (uint32_t *) 0xffff0000;
    *vec_addr = 42;
    println("vec_addr: {}", F(*vec_addr));

    init_kern_vector_table();

    enable_interrupts();

    println("entering loop");
    while (true) {
        println("loop 🔄");
        sleep(1000000);
    }
}
