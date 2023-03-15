#include "../hardware/uart.h"
#include "../stdlib/format.h"
#include "page.h"

int main(void) {
    enable_vm();

    uart_init();

    int x = debug(123, .base = 16);
    println("this is a number: {}", F(x - 23));

    // Execute undefined instruction to trigger exception handler
    asm volatile("udf #0");

    while (1) {
        asm("nop");
    }
}
