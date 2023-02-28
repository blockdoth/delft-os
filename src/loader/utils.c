#include "utils.h"

void sleep_cycles(uint32_t cycle_count) {
    while (cycle_count--) {
        asm("nop");
    }
}
