#include "../hardware/uart.h"
#include "../stdlib/format.h"
#include "page.h"

int get_mem() {
    memory_segment_t mem;
    get_memory_segments(&mem);
    return 1;
}

int get_rev() {
    board_info_t info;
    int res = get_board_info(&info);
    return res;
}

int main(void) {
    enable_vm();

    uart_init();

    println("something");

    println("another");

    while (1) {
        asm("nop");
    }
}
