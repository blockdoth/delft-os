#include "devicetree.h"
#include "exception.h"
#include "kmalloc.h"
#include "linker.h"
#include "mailbox.h"
#include "page.h"
#include "physical_allocator.h"
#include "hardware/interrupt.h"
#include "hardware/timer.h"
#include "hardware/uart.h"
#include "stdlib/format.h"

/**
 * \brief kernel entry point (after boot)
 * \param dtb address of the device tree blob (passed in r0)
 */
[[noreturn, gnu::used]]
void kmain(void *dtb) {
    // QEMU does not pass the DTB address in registers, but instead always
    // places it at a fixed location.  So if the DTB from the registers was 0,
    // it is assumed that QEMU is in use, and its DTB will be loaded instead.

    // ReSharper disable once CppPointerToIntegralConversion
    if (!dtb) dtb = (void *) 0x10000;
    dtb += VIRTUAL_OFFSET;

    uart_init();

    memory_segment_t mem_info;
    if (get_memory_segments(&mem_info) == 1) {
        println("Failed to get memory!");
    } else {
        println("ARM RAM from {}; size= {}", F(mem_info.addr,.base = 16), F(mem_info.size,.base = 16));
    }

    device_info_t devinfo = parse_device_tree(dtb);
    if (devinfo.memory_map_size > 0 && devinfo.parse_error == DT_PARSE_SUCCESS) {
        println(
            "DTB: ARM RAM from 0x{}; size= 0x{}",
            F(devinfo.memory_map[0].addr, .base = 16), F(devinfo.memory_map[0].size, .base = 16)
        );
    }

    init_pa(&kernel_main_end, mem_info.size);
    println("initing kernel vector table");
    init_kern_vector_table();
    enable_interrupts();


    if (!kmalloc_init())
        println("kmalloc init failed");
    else {
        println("kmalloc initialized");
        void *ptr = kmalloc(2049);
        void *ptr2 = kmalloc(1000);
        void *ptr3 = kmalloc(1000);
        if (!ptr || !ptr2 || !ptr3) {
            println("kmalloc failed");
        } else {
            println("kmalloc succeeded");
            kfree(ptr);
            kfree(ptr2);
            void* ptr4 = kmalloc(100);
            kfree(ptr3);
            kfree(ptr4);
        }
    }


    println("entering loop");
    while (true) {
        // println("loop 🔄");
        sleep(1000000);
    }
}
