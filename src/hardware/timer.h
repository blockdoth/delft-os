#ifndef TIMER_H
#define TIMER_H

#include "../stdlib/types.h"
#include "mmio.h"

// From BCM2835 ARM Peripherals 12.1 System Timer Registers
#define SYSTEM_TIMER_START 0x3000
#define CS  (SYSTEM_TIMER_START + 0x00)
#define CLO (SYSTEM_TIMER_START + 0x04)
#define CHI (SYSTEM_TIMER_START + 0x08)
#define C0  (SYSTEM_TIMER_START + 0x0C)
#define C1  (SYSTEM_TIMER_START + 0x10)
#define C2  (SYSTEM_TIMER_START + 0x14)
#define C3  (SYSTEM_TIMER_START + 0x18)

typedef struct {
    bool timer0_match_detected : 1;
    bool timer1_match_detected : 1;
    bool timer2_match_detected : 1;
    bool timer3_match_detected : 1;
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

// Mid level API

bool check_timer_0();
bool check_timer_1();
bool check_timer_2();
bool check_timer_3();

uint64_t read_counter();

void set_timer_0(uint32_t interval);
void set_timer_1(uint32_t interval);
void set_timer_2(uint32_t interval);
void set_timer_3(uint32_t interval);

//

#define INTERRUPT_START 0xB000
#define INTERRUPT_ENABLE_1_START (INTERRUPT_START + 0x210)
#define INTERRUPT_ENABLE_2_START (INTERRUPT_START + 0x214)
#define INTERRUPT_ENABLE_BASIC_START (INTERRUPT_START + 0x218)

void enable_timer_interrupt();

#endif
