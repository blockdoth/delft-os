#include "timer.h"

// Low-level API

struct system_timer_registers {
    control_status_t control_status;
    uint32_t counter_low;
    uint32_t counter_high;
    uint32_t compare_0;
    uint32_t compare_1;
    uint32_t compare_2;
    uint32_t compare_3;
};

static volatile struct system_timer_registers* const timer =
(volatile struct system_timer_registers*)(MMIO_START + SYSTEM_TIMER_START);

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

static volatile struct interrupt_enable_registers* const interrupt =
(volatile struct interrupt_enable_registers*)(MMIO_START + INTERRUPT_START + INTERRUPT_OFFSET);

control_status_t read_control_status() {
    return timer->control_status;
}

uint32_t read_counter_lower_bits() {
    return timer->counter_low;
}

uint32_t read_counter_higher_bits() {
    return timer->counter_high;
}

uint32_t read_compare_0() {
    return timer->compare_0;
}
uint32_t read_compare_1() {
    return timer->compare_1;
}
uint32_t read_compare_2() {
    return timer->compare_2;
}
uint32_t read_compare_3() {
    return timer->compare_3;
}

void write_compare_0(uint32_t value) {
    timer->compare_0 = value;
}
void write_compare_1(uint32_t value) {
    timer->compare_1 = value;
}
void write_compare_2(uint32_t value) {
    timer->compare_2 = value;
}
void write_compare_3(uint32_t value) {
    timer->compare_3 = value;
}

void clear_match_0() {
    timer->control_status.match_detected_timer_0 = true;
}
void clear_match_1() {
    timer->control_status.match_detected_timer_1 = true;
}
void clear_match_2() {
    timer->control_status.match_detected_timer_2 = true;
}
void clear_match_3() {
    timer->control_status.match_detected_timer_3 = true;
}

void enable_timer_interrupt_0() {
    interrupt->enable_irq_1 = (1 << 0);
}
void enable_timer_interrupt_1() {
    interrupt->enable_irq_1 = (1 << 1);
}
void enable_timer_interrupt_2() {
    interrupt->enable_irq_1 = (1 << 2);
}
void enable_timer_interrupt_3() {
    interrupt->enable_irq_1 = (1 << 3);
}

void disable_timer_interrupt_0() {
    interrupt->disable_irq_1 = (1 << 0);
}
void disable_timer_interrupt_1() {
    interrupt->disable_irq_1 = (1 << 1);
}
void disable_timer_interrupt_2() {
    interrupt->disable_irq_1 = (1 << 2);
}
void disable_timer_interrupt_3() {
    interrupt->disable_irq_1 = (1 << 3);
}

// High-level API

void sleep(uint32_t microseconds) {
    clear_match_1();
    write_compare_1(read_counter_lower_bits() + microseconds);
    enable_timer_interrupt_1();
    asm("wfi"); // wait for interrupt
    disable_timer_interrupt_1();
}
