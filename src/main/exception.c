#include <stdint.h>
#include "exception.h"
#include "stdlib/format.h"
#include "hardware/mmio.h"
#include "page.h"
#include "linker.h"
#include "hardware/timer.h"
#include "hardware/interrupt.h"

[[gnu::used, gnu::naked]]
[[gnu::section(".kernel_itbl")]]
void kernel_vector_table(void) {
    // Reset Exception
    asm("b handle_reset");
    // Undefined Instruction Exception
    asm("ldr pc, =handle_undef_instruction");
    // Software Interrupt Exception
    asm("ldr pc, =handle_software_interrupt");
    // External/Internal Prefetch Abort
    asm("ldr pc, =handle_prefetch_abort");
    // External/Internal Data Abort
    asm("ldr pc, =handle_page_fault");
    // No exception
    asm("nop");
    // Interrupt Request Exception
    asm("ldr pc, =handle_irq");
    // Fast Interrupt Request Exception
    asm("ldr pc, =handle_fiq");
}

/**
 * Copy over the kernel table data to the correct location in memory. Probably 0xFFFF00000
 */
void init_kern_vector_table(void) {
    allocate_l2_table(HIGH_VECTOR, 0b01);

    // Copy the second stage interrupt vector table to the high position.
    uint32_t *dst = (uint32_t*) HIGH_VECTOR;
    for (uint32_t const *src = kernel_itbl_beg; src < kernel_itbl_end;)
        *dst++ = *src++;

    // Enable high exception vectors, in 3.2.7 c1, Control Register
    uint32_t cr;
    asm volatile ("mrc p15, 0, %0, c1, c0, 0" : "=r" (cr));
    cr |= 1UL << 13; // Enable high exception vectors
    asm volatile ("mcr p15, 0, %0, c1, c0, 0" :: "r" (cr));
}

[[gnu::used]]
[[gnu::interrupt("UNDEF")]]
void handle_undef_instruction(void) {
    uint32_t addr = 0;

    // Get address of violating instruction
    asm volatile("mov %[result], r14" : [result] "=r" (addr));
    addr -= 0x4u;

    println("Undefined instruction at address {}", F(addr, .base = 16));
}

[[gnu::used]]
[[gnu::interrupt("SWI")]]
void handle_software_interrupt(void) {
    uint32_t syscall_num = -1;

    // Get system call number from register r7
    // https://man7.org/linux/man-pages/man2/syscall.2.html
    asm volatile("mov %[result], r7" : [result] "=r" (syscall_num));

    // TODO: save registers r0-r6 and service syscalls
    println("Software interrupt with syscall number {}", F(syscall_num));
}

[[gnu::used]]
[[gnu::interrupt("ABORT")]]
void handle_prefetch_abort(void) {
    uint32_t addr = 0;

    // Get address of invalid instruction
    asm volatile("mov %[result], r14" : [result] "=r" (addr));
    addr -= 0x4u;

    println("Prefetch abort at address {}", F(addr, .base = 16));

    // I don't know how to handle this, so just hang.
    while (1) {
        asm("nop");
    }
}

[[gnu::used]]
[[gnu::interrupt("ABORT")]]
void handle_page_fault(void) {
    uint32_t addr = 0;

    // Get address of instruction that raised exception
    asm volatile("mov %[result], r14" : [result] "=r" (addr));
    addr -= 0x8u;

    println("Page fault triggered by instruction at address {}", F(addr, .base = 16));
}

[[gnu::used]]
[[gnu::interrupt("IRQ")]]
void handle_irq(void) {
    // We don't need to save registers (I think)
    // https://clang.llvm.org/docs/AttributeReference.html#id510

    uint32_t basic_pending = interrupt_registers->irq_basic_pending;
    debug(basic_pending, .base = 2);

    if (basic_pending & (1 << 8)) {
        uint32_t pending_1 = interrupt_registers->irq_pending_1;
        debug(pending_1, .base = 2);

        // TODO call timer handler (it should clear the correct match and do other things)
        if (pending_1 & (1 << 0)) {
            clear_match_0();
        } else if (pending_1 & (1 << 1)) {
            clear_match_1();
        } else if (pending_1 & (1 << 2)) {
            clear_match_2();
        } else if (pending_1 & (1 << 3)) {
            clear_match_3();
        } else {
            // TODO handle other interrupts
            println("TODO");
        }
    } else if (basic_pending & (1 << 9)) {
        uint32_t pending_2 = interrupt_registers->irq_pending_2;
        debug(pending_2, .base = 2);

        // TODO handle other interrupts
        println("TODO");
    }
}

[[gnu::used]]
[[gnu::interrupt("FIQ")]]
void handle_fiq(void) {
    println("FIQ!");
    // You can select exactly one interrupt to be a fast-interrupt.
    // To do this, set the FIQ register according to the manual
    // (BCM2835 ARM Peripherals, 7.5 Interrupts, FIQ Register).
}
