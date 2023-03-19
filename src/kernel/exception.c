#include <stdint.h>
#include "exception.h"
#include "../stdlib/format.h"
#include "../hardware/mmio.h"
#include "page.h"

void handle_undef_instruction() {
    uint32_t addr = 0;

    // Get address of violating instruction
    asm volatile("mov %[result], r14" : [result] "=r" (addr));
    addr -= 0x4u;

    println("Undefined instruction at address {}", F(addr, .base = 16));

    // Move to address of next instruction stored in r14
    asm volatile("movs pc, r14");
}

void init_vector_table() {
    allocate_l2_table(HIGH_VECTOR, 0b01);

    // branch instructions
    mmio_write_no_offset(HIGH_VECTOR + 0x00, BRANCH_INSTRUCTION);
    mmio_write_no_offset(HIGH_VECTOR + 0x04, BRANCH_INSTRUCTION);

    // actual addresses of exception handlers
    mmio_write_no_offset(HIGH_VECTOR + 0x20, (uint32_t) &handle_reset);
    mmio_write_no_offset(HIGH_VECTOR + 0x24, (uint32_t) &handle_undef_instruction);

    // enable high exception vectors, in 3.2.7 c1, Control Register
    asm volatile( 
        // Read Control Register configuration data into r0
        "mrc p15, 0, r0, c1, c0, 0\n"

        // enable bit 13 (V bit) 1 = High exception vectors selected, address range = 0xFFFF0000-0xFFFF001C
        "orr r0, #0x2000\n"

        // Write r0 to Control Register configuration data
        "mcr p15, 0, r0, c1, c0, 0\n"
    );
}   
