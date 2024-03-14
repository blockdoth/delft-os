#include "hardware/gpio.h"
#include "hardware/mmio.h"

void sleep_cycles(uint32_t cycle_count) {
    while (cycle_count--) {
        asm("nop");
    }
}

void gpio_set_function(uint8_t gpio_id, gpio_function_t gpio_function) {
    // No random overwrite with high pin numbers
    if (gpio_id > GPIO_PIN_COUNT) return;
    uint8_t base_reg = gpio_id / 10;
    uint8_t field_off = gpio_id % 10;
    mmio_write(GPIO_START_OFFSET + base_reg * 4, gpio_function << 3 * field_off);
}

void gpio_set_pupd_single(uint8_t gpio_id, gpio_pupd_mode_t pupd_mode) {
    mmio_write(GPIO_GPPUD, pupd_mode);

    sleep_cycles(150);

    if (gpio_id < 32) {
        mmio_write(GPIO_GPPUDCLK0, (1 << gpio_id));
    } else {
        mmio_write(GPIO_GPPUDCLK1, (1 << (gpio_id - 32)));
    }

    sleep_cycles(150);

    mmio_write(GPIO_GPPUD, 0);
    mmio_write(GPIO_GPPUDCLK0, 0);
    mmio_write(GPIO_GPPUDCLK1, 0);
}

void gpio_set_pupd_batch(uint32_t low_half, uint32_t high_half, gpio_pupd_mode_t pupd_mode) {
    mmio_write(GPIO_GPPUD, pupd_mode);

    sleep_cycles(150);

    mmio_write(GPIO_GPPUDCLK0, low_half);
    mmio_write(GPIO_GPPUDCLK1, high_half);

    sleep_cycles(150);

    mmio_write(GPIO_GPPUD, 0);
    mmio_write(GPIO_GPPUDCLK0, 0);
    mmio_write(GPIO_GPPUDCLK1, 0);
}
