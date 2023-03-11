#include "../hardware/uart.h"
#include "../stdlib/format.h"
#include "page.h"

int main(void) {
    enable_vm();

    uart_init();

    println("something");

    println("another");

    while (1) {
        asm("nop");
    }
}
