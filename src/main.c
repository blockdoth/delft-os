#include "hardware/uart.h"
#include "mailbox.h"
#include "stdlib/format.h"
#include "linker.h"
#include "page.h"
#include "devicetree.h"
#include "exception.h"
#include "physical_allocator.h"
#include "exception.h"

[[noreturn, gnu::used]]
void kmain(void* dtb) {
    // QEMU does not pass the DTB address in registers, but instead always
    // places it at a fixed location.  So if the DTB from the registers was 0,
    // it is assumed that QEMU is in use, and its DTB will be loaded instead.
    if (!dtb) dtb = (void*)0x10000;
    dtb += VIRTUAL_OFFSET;

    uart_init();

    println("DTB pointer @ 0x{}", F((uint32_t)dtb, .base = 16));

    memory_segment_t mem_info;
    if (get_memory_segments(&mem_info) == 1) {
        println("[ERROR]: Failed to get memory");
    } else {
        println("ARM RAM from {}; size= {}", F(mem_info.addr, .base = 16), F(mem_info.size, .base = 16));
    }

    device_info_t devinfo = parse_device_tree(dtb);
    if (devinfo.memory_map_size > 0 && devinfo.parse_error == DT_PARSE_SUCCESS) {
        println("DTB: ARM RAM from 0x{}; size= 0x{}", F(devinfo.memory_map[0].addr, .base = 16), F(devinfo.memory_map[0].size, .base = 16));
    }

    // TODO: Define this value (the address of the first unused byte of memory) elsewhere.
    init_pa(0x80108000, mem_info.size);

    init_vector_table();

    // Execute undefined instruction to trigger exception handler
    asm volatile("udf #0");

    // Execute software interrupt instruction to trigger SWI handler
    asm volatile("swi #0");

    // Execute breakpoint instruction to trigger prefetch abort handler
    asm volatile("bkpt #0");

    // Trigger data abort exception handler
    asm volatile(
        "mov r1, #0\n"
        "ldr r0, [r1]\n"
    );

    unsigned int ra;
    unsigned int rb;
    // unsigned int rc;
    unsigned int rx;
    unsigned int interval;

    int x = debug(123, .base = 16);

    interval = 0x00100000;
    rx = mmio_read(CLO);
    rx += interval;
    mmio_write(C1, rx);
    mmio_write(CS, 2);
    for (rb = 0;rb < 4;rb++)
    {
        while (1)
        {
            ra = mmio_read(CS);
            if (ra & 2) break;
        }
        rx += interval;
        mmio_write(C1, rx);
        mmio_write(CS, 2);

        println("this is a number: {}", F(x - 23));
    }

    while (1) {
        asm("nop");
    }
}
