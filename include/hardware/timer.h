#ifndef TIMER_H
#define TIMER_H

#include "mmio.h"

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

// Block for the given amount of microseconds.
// Uses the `wfi` instruction (Wait for Interrupt) which allows
// the processor to go into low power mode while waiting.
void sleep(uint32_t microseconds);

#endif
