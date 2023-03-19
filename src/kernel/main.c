#include "../hardware/uart.h"
#include "../loader/mailbox.h"
#include "../stdlib/format.h"
#include "page.h"
#include "exception.h"
#include "physical_allocator.h"
#include "exception.h"

int main(void) {

    enable_vm();

    uart_init();

    memory_segment_t mem_info;
    if (get_memory_segments(&mem_info) == 1) {
        println("[ERROR]: Failed to get memory");
    } else {
        println("ARM RAM from {}; size= {}", F(mem_info.addr, .base=16), F(mem_info.size, .base=16));
    }

    init_pa(KERNEL_TOP, mem_info.size);

    init_vector_table();

    // Execute undefined instruction to trigger exception handler
    asm volatile("udf #0");

    // Execute software interrupt instruction to trigger SWI handler
    asm volatile("swi #0");

    while (1) {
        asm("nop");
    }
}
