#include "uart.h"
#include "gpio.h"
#include "mmio.h"

void uart_init() {
    // Setup GPIO
    gpio_set_function(14, MODE_AF0);
    gpio_set_function(15, MODE_AF0);
    gpio_set_pupd_batch(0b11 << 14, 0, PUPD_OFF);

    // Mask UART interrupts - 0s are don't cares, unsupported interrupts
    mmio_write(UART_IMSC, 0b11111110010);

    // Setup UART baud rate
    // target baud rate: 115200
    // div = freq/(16 * baud); freq = 3 MHz
    // div = 1.6276041666666667
    // IBRD = 1
    // FBRD = 0.6276041666666667 * 64 + 0.5 = 40.66666666666667 => 40
    mmio_write(UART_IBRD, 1);
    mmio_write(UART_FBRD, 40);

    // Enable UART, transmit and receive
    mmio_write(UART_CR, 1 | (1 << 8) | (1 << 9));
}

uint8_t uart_recv() {
    while ((mmio_read(UART_FR) & (1 << 6)) == 0) ;
    return (uint8_t)(mmio_read(UART_DR) & 0xff);
}

void uart_send(uint8_t value) {
    while ((mmio_read(UART_FR) & (1 << 5)) == 1) ;
    mmio_write(UART_DR, value);
}
