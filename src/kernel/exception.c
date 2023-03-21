#include <stdint.h>
#include "exception.h"
#include "../stdlib/format.h"
#include "../hardware/mmio.h"
#include "page.h"

void init_vector_table(void) {
    allocate_l2_table(HIGH_VECTOR, 0b01);

    // branch instructions
    mmio_write_no_offset(HIGH_VECTOR + 0x00, BRANCH_INSTRUCTION);
    mmio_write_no_offset(HIGH_VECTOR + 0x04, BRANCH_INSTRUCTION);
    mmio_write_no_offset(HIGH_VECTOR + 0x08, BRANCH_INSTRUCTION);
    mmio_write_no_offset(HIGH_VECTOR + 0x0C, BRANCH_INSTRUCTION);
    mmio_write_no_offset(HIGH_VECTOR + 0x10, BRANCH_INSTRUCTION);

    // Reserved handler at 0x14 followed by interrupt handlers
    mmio_write_no_offset(HIGH_VECTOR + 0x18, BRANCH_INSTRUCTION);
    mmio_write_no_offset(HIGH_VECTOR + 0x1C, BRANCH_INSTRUCTION);

    // actual addresses of exception handlers
    mmio_write_no_offset(HIGH_VECTOR + 0x20, (uint32_t) &handle_reset);
    mmio_write_no_offset(HIGH_VECTOR + 0x24, (uint32_t) &handle_undef_instruction);
    mmio_write_no_offset(HIGH_VECTOR + 0x28, (uint32_t) &handle_software_interrupt);
    mmio_write_no_offset(HIGH_VECTOR + 0x2C, (uint32_t) &handle_prefetch_abort);
    mmio_write_no_offset(HIGH_VECTOR + 0x30, (uint32_t) &handle_page_fault);
    mmio_write_no_offset(HIGH_VECTOR + 0x38, (uint32_t) &handle_irq);
    mmio_write_no_offset(HIGH_VECTOR + 0x3C, (uint32_t) &handle_fiq);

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

void handle_undef_instruction(void) {
    uint32_t addr = 0;

    // Get address of violating instruction
    asm volatile("mov %[result], r14" : [result] "=r" (addr));
    addr -= 0x4u;

    println("Undefined instruction at address {}", F(addr, .base = 16));

    // Move to address of next instruction stored in r14
    asm volatile("movs pc, r14");
}

void handle_software_interrupt(void) {
    uint32_t syscall_num = -1;

    // Get system call number from register r7
    // https://man7.org/linux/man-pages/man2/syscall.2.html
    asm volatile("mov %[result], r7" : [result] "=r" (syscall_num));

    // TODO: save registers r0-r6 and service syscalls
    println("Software interrupt with syscall number {}", F(syscall_num));

    // Move to address of next instruction stored in r14
    asm volatile("movs pc, r14");
}

void handle_prefetch_abort(void) {
    uint32_t addr = 0;

    // Get address of invalid instruction
    asm volatile("mov %[result], r14" : [result] "=r" (addr));
    addr -= 0x4u;

    println("Aborted invalid instruction at address {}", F(addr, .base = 16));

    // Move to address of next instruction stored in r14
    asm volatile("movs pc, r14");
}

void handle_page_fault(void) {
    uint32_t addr = 0;

    // Get address of instruction that raised exception
    asm volatile("mov %[result], r14" : [result] "=r" (addr));
    addr -= 0x8u;

    println("Page fault triggered by instruction at address {}", F(addr, .base = 16));

    // Restore PC to aborted instruction (manual 2.12.10)
    asm volatile("subs pc, r14, #8");
}

void handle_irq(void) {
    uint32_t addr = 0;

    asm volatile("mov %[result], r14" : [result] "=r" (addr));
    addr -= 0x8u;

    // TODO: service IRQ
    println("Interrupt triggered by instruction at address {}", F(addr, .base = 16));

    // Restore PC to next instruction (ARM manual A2.6.8)
    asm volatile("subs pc, r14, #4");
}

void handle_fiq(void) {
    uint32_t addr = 0;
    
    asm volatile("mov %[result], r14" : [result] "=r" (addr));
    addr -= 0x8u;

    // TODO: service FIQ
    println("Fast interrupt triggered by instruction at address {}", F(addr, .base = 16));

    // Restore PC to next instruction (ARM manual A2.6.9)
    asm volatile("subs pc, r14, #4");
}

