#include "../hardware/uart.h"
#include "../loader/mailbox.h"
#include "../stdlib/format.h"
#include "page.h"

int main(void) {

    void *dtb;
    asm("mov %0, r2" : "=r"(dtb));

    enable_vm();

    uart_init();

    println("DTB pointer @ 0x{}", F((uint32_t)dtb, .base=16));

    memory_segment_t mem_info;
    if (get_memory_segments(&mem_info) == 1) {
        println("[ERROR]: Failed to get memory");
    } else {
        // FIXME: will return addr 0, size 0 - mailbox doesn't like ARM MMU enabled
        println("ARM RAM from {}; size= {}", F(mem_info.addr, .base=16), F(mem_info.size, .base=16));
    }

    println("something");

    println("another");

    while (1) {
        asm("nop");
    }
}
