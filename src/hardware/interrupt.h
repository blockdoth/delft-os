#ifndef INTERRUPT_H
#define INTERRUPT_H

#include "mmio.h"

// From BCM2835 ARM Peripherals 7.5 Interrupt Registers
#define INTERRUPT_START 0xB000
#define INTERRUPT_OFFSET 0x200

struct interrupt_enable_registers {
    uint32_t irq_basic_pending;
    uint32_t irq_pending_1;
    uint32_t irq_pending_2;
    uint32_t fiq_control;
    uint32_t enable_irq_1;
    uint32_t enable_irq_2;
    uint32_t enable_basic_irq;
    uint32_t disable_irq_1;
    uint32_t disable_irq_2;
    uint32_t disable_basic_irq;
};

static volatile struct interrupt_enable_registers* const interrupt_registers =
(volatile struct interrupt_enable_registers*)(MMIO_START + INTERRUPT_START + INTERRUPT_OFFSET);

// Unset the 7th bit in CPSR which enables normal interrupts.
void enable_interrupts(void);

// Unset the 6th bit in CPSR which enables fast interrupts.
void enable_fast_interrupts(void);

// Set the 7th bit in CPSR which disables normal interrupts.
// You do not need to call this in interrupt handlers
// since they automatically disable interrupts
// (see ARM Architecture Reference Manual A2.6).
void disable_interrupts(void);

// Set the 6th bit in CPSR which disables fast interrupts.
// You do not need to call this in FIQ, since it is done automatically
// (see ARM Architecture Reference Manual A2.6).
void disable_fast_interrupts(void);

#endif
