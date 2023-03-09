#include "../hardware/uart.h"
#include "../stdlib/format.h"
#include "page.h"

int main(int x) {
    enable_vm();

    uart_init();

    println("something");

    println("another");

    return x + 2;
}
