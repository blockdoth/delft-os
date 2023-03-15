#include <stdint.h>
#include "exception.h"
#include "../stdlib/format.h"

void handle_undef_instruction() {
    uint32_t addr = 0;

    // Get address of violating instruction
    asm volatile("mov %[result], r14" : [result] "=r" (addr));
    addr -= 0x4u;

    println("Undefined instruction at address {}", F(addr, .base = 16));

    // Move to address of next instruction stored in r14
    asm volatile("movs pc, r14");
}

