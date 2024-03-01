#ifndef GPIO_H
#define GPIO_H

#include "../stdlib/types.h"

#define GPIO_START_OFFSET 0x200000
#define GPIO_GPPUD 0x200094
#define GPIO_GPPUDCLK0 0x200098
#define GPIO_GPPUDCLK1 0x20009C

#define GPIO_PIN_COUNT 53

// Define GPIO functions input output and alternate functions 0..5
enum GPIO_FUNCTION {
    MODE_INPUT = 0b000,
    MODE_OUTPUT = 0b001,
    MODE_AF0 = 0b100,
    MODE_AF1 = 0b101,
    MODE_AF2 = 0b110,
    MODE_AF3 = 0b111,
    MODE_AF4 = 0b011,
    MODE_AF5 = 0b010
};

enum GPIO_PUPD {
    PUPD_OFF = 0b00,
    PUPD_PULLDOWN = 0b01,
    PUPD_PULLUP = 0b10
};

typedef enum GPIO_FUNCTION gpio_function_t;
typedef enum GPIO_PUPD gpio_pupd_mode_t;

void gpio_set_function(uint8_t gpio_id, gpio_function_t gpio_function);
void gpio_set_pupd_single(uint8_t gpio_id, gpio_pupd_mode_t pupd_mode);
void gpio_set_pupd_batch(uint32_t low_half, uint32_t high_half, gpio_pupd_mode_t pupd_mode);

#endif
