#ifndef TIMER_H
#define TIMER_H

#include "../stdlib/types.h"
#include "mmio.h"

// From BCM2835 ARM Peripherals 12.1 System Timer Registers
#define SYSTEM_TIMER_START 0x3000

// From BCM2835 ARM Peripherals 7.5 Interrupt Registers
#define INTERRUPT_START 0xB000
#define INTERRUPT_OFFSET 0x200

typedef struct {
    bool match_detected_timer_0 : 1;
    bool match_detected_timer_1 : 1;
    bool match_detected_timer_2 : 1;
    bool match_detected_timer_3 : 1;
    uint32_t reserved : 28;
} control_status_t;

// Low level API

control_status_t read_control_status();

uint32_t read_counter_lower_bits();
uint32_t read_counter_higher_bits();

uint32_t read_compare_0();
uint32_t read_compare_1();
uint32_t read_compare_2();
uint32_t read_compare_3();

void write_compare_0(uint32_t value);
void write_compare_1(uint32_t value);
void write_compare_2(uint32_t value);
void write_compare_3(uint32_t value);

void clear_match_0();
void clear_match_1();
void clear_match_2();
void clear_match_3();

void enable_timer_interrupt_0();
void enable_timer_interrupt_1();
void enable_timer_interrupt_2();
void enable_timer_interrupt_3();

void disable_timer_interrupt_0();
void disable_timer_interrupt_1();
void disable_timer_interrupt_2();
void disable_timer_interrupt_3();

// High level API

void sleep(uint32_t value);

#endif
