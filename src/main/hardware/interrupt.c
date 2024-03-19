#include "hardware/interrupt.h"

void enable_interrupts(void) {
    uint32_t cpsr;
    asm volatile ("mrs %0, cpsr" : "=r" (cpsr));
    cpsr &= ~(1UL << 7);
    asm volatile ("msr cpsr_c, %0" :: "r" (cpsr) : "memory");
}

void enable_fast_interrupts(void) {
    uint32_t cpsr;
    asm volatile ("mrs %0, cpsr" : "=r" (cpsr));
    cpsr &= ~(1UL << 6);
    asm volatile ("msr cpsr_c, %0" :: "r" (cpsr) : "memory");
}

void disable_interrupts(void) {
    uint32_t cpsr;
    asm volatile ("mrs %0, cpsr" : "=r" (cpsr));
    cpsr |= 1UL << 7;
    asm volatile ("msr cpsr_c, %0" :: "r" (cpsr) : "memory");
}

void disable_fast_interrupts(void) {
    uint32_t cpsr;
    asm volatile ("mrs %0, cpsr" : "=r" (cpsr));
    cpsr |= 1UL << 6;
    asm volatile ("msr cpsr_c, %0" :: "r" (cpsr) : "memory");
}
