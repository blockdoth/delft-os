#include "../hardware/uart.h"
#include "../stdlib/format.h"
#include "page.h"

int main(void) {
    memory_segment_t mem_info;
    if (get_memory_segments(&mem_info) == 1) {
        println("[ERROR]: Failed to get memory");
    } else {
        println("ARM RAM from {}; size= {}", F(mem_info.addr, .base=16), F(mem_info.size, .base=16));
    }

    enable_vm();

    uart_init();

    println("something");

    println("another");

    while (1) {
        asm("nop");
    }
}
