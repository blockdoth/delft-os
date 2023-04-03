#include <stdint.h>
#include "exception.h"
#include "stdlib/format.h"
#include "hardware/mmio.h"
#include "page.h"
#include "linker.h"
#include "hardware/timer.h"

void init_vector_table(void) {
    allocate_l2_table(HIGH_VECTOR, 0b01);

    // Copy the interrupt vector table to the high position.
    uint32_t* dst = (uint32_t*)0xFFFF0000;
    for (uint32_t const* src = kernel_itbl_beg; src < kernel_itbl_end;)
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

    // Move to address of next instruction stored in r14
    // asm volatile("movs pc, r14");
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

    // Move to address of next instruction stored in r14
    // asm volatile("movs pc, r14");
}

[[gnu::used]]
[[gnu::interrupt("ABORT")]]
void handle_prefetch_abort(void) {
    uint32_t addr = 0;

    // Get address of invalid instruction
    asm volatile("mov %[result], r14" : [result] "=r" (addr));
    addr -= 0x4u;

    println("Aborted invalid instruction at address {}", F(addr, .base = 16));

    // Move to address of next instruction stored in r14
    // asm volatile("movs pc, r14");
}

[[gnu::used]]
[[gnu::interrupt("ABORT")]]
void handle_page_fault(void) {
    uint32_t addr = 0;

    // Get address of instruction that raised exception
    asm volatile("mov %[result], r14" : [result] "=r" (addr));
    addr -= 0x8u;

    println("Page fault triggered by instruction at address {}", F(addr, .base = 16));

    // Restore PC to aborted instruction (manual 2.12.10)
    // asm volatile("subs pc, r14, #8");
}

[[gnu::used]]
[[gnu::interrupt("IRQ")]]
void handle_irq(void) {
    // TODO save and restore registers

    println("IRQ!");

    uint32_t basic_pending = mmio_read(0xB200);
    uint32_t pending_1 = mmio_read(0xB204);
    uint32_t pending_2 = mmio_read(0xB208);

    debug(basic_pending);
    debug(pending_1);
    debug(pending_2);

    clear_match_3();

    // TODO service interrupt
}

[[gnu::used]]
[[gnu::interrupt("FIQ")]]
void handle_fiq(void) {
    // TODO setup fast interrupts?
    println("FIQ!");
}

