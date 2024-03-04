#include "hardware/uart.h"
#include "hardware/timer.h"
#include "hardware/interrupt.h"
#include "mailbox.h"
#include "stdlib/format.h"
#include "../linker.h"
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

    init_kern_vector_table();

    enable_interrupts();

    asm("udf #1");

    println("entering loop");
    while (true) {
        println("loop 🔄");
        sleep(1000000);
    }
}

[[gnu::used, gnu::naked]]
[[gnu::section(".kernel_itbl")]]
void kern_vector_table(void) {
    // Reset Exception
    asm("b handle_reset");
    // Undefined Instruction Exception
    asm("ldr pc, =handle_undef_instruction");
    // Software Interrupt Exception
    asm("ldr pc, =handle_software_interrupt");
    // External/Internal Prefetch Abort
    asm("ldr pc, =handle_prefetch_abort");
    // External/Internal Data Abort
    asm("ldr pc, =handle_page_fault");
    // No exception
    asm("nop");
    // Interrupt Request Exception
    asm("ldr pc, =handle_irq");
    // Fast Interrupt Request Exception
    asm("ldr pc, =handle_fiq");
}
