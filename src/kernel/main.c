#include "../hardware/uart.h"
#include "../loader/mailbox.h"
#include "../stdlib/format.h"
#include "page.h"
#include "physical_allocator.h"

extern uint32_t __KERNEL_TOP[];

int main(void) {

    enable_vm();

    uart_init();

    memory_segment_t mem_info;
    if (get_memory_segments(&mem_info) == 1) {
        println("[ERROR]: Failed to get memory");
    } else {
        // FIXME: will return addr 0, size 0 - mailbox doesn't like ARM MMU enabled
        println("ARM RAM from {}; size= {}", F(mem_info.addr, .base=16), F(mem_info.size, .base=16));
    }

    init_pa((uint32_t)__KERNEL_TOP, mem_info.size);

    println("something");

    // Execute undefined instruction to trigger exception handler
    asm volatile("udf #0");

    while (1) {
        asm("nop");
    }
}
