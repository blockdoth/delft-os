#include "timer.h"

control_status_t read_control_status() {
    uint32_t x = mmio_read(CS);
    return *(control_status_t*)&x;
}

uint32_t read_counter_lower_bits() {
    return mmio_read(CLO);
}

uint32_t read_counter_higher_bits() {
    return mmio_read(CHI);
}

uint32_t read_compare_0() {
    return mmio_read(C0);
}
uint32_t read_compare_1() {
    return mmio_read(C1);
}
uint32_t read_compare_2() {
    return mmio_read(C2);
}
uint32_t read_compare_3() {
    return mmio_read(C3);
}

void write_compare_0(uint32_t value) {
    mmio_write(C0, value);
}
void write_compare_1(uint32_t value) {
    mmio_write(C1, value);
}
void write_compare_2(uint32_t value) {
    mmio_write(C2, value);
}
void write_compare_3(uint32_t value) {
    mmio_write(C3, value);
}

void clear_match_0() {
    mmio_write(CS, 1);
}
void clear_match_1() {
    mmio_write(CS, 2);
}
void clear_match_2() {
    mmio_write(CS, 4);
}
void clear_match_3() {
    mmio_write(CS, 8);
}

bool check_timer_0() {
    return read_control_status().timer0_match_detected;
}
bool check_timer_1() {
    return read_control_status().timer1_match_detected;
}
bool check_timer_2() {
    return read_control_status().timer2_match_detected;
}
bool check_timer_3() {
    return read_control_status().timer3_match_detected;
}

uint64_t read_counter() {
    uint64_t high = read_counter_higher_bits();
    uint64_t low = read_counter_lower_bits();
    return (high << 32) + low;
}

void set_timer_0(uint32_t interval) {
    uint32_t value = read_counter_lower_bits() + interval;
    write_compare_0(value);
    clear_match_0();
}
void set_timer_1(uint32_t interval) {
    uint32_t value = read_counter_lower_bits() + interval;
    write_compare_1(value);
    clear_match_1();
}
void set_timer_2(uint32_t interval) {
    uint32_t value = read_counter_lower_bits() + interval;
    write_compare_2(value);
    clear_match_2();
}
void set_timer_3(uint32_t interval) {
    uint32_t value = read_counter_lower_bits() + interval;
    write_compare_3(value);
    clear_match_3();
}

//

void enable_timer_interrupt() {
    // Timers 0 and 2 are apparently used by GPU?
    mmio_write(INTERRUPT_ENABLE_1_START, mmio_read(INTERRUPT_ENABLE_1_START) | 0b1010);
}
