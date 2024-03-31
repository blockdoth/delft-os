/**
 * Information exported from the kernel's linker script.
 *
 * This must be kept synchronized with the linker script; it is not possible to
 * directly import data from it, so any changes there must be reflected here
 * (and vice versa).
 */

// ReSharper disable CppRedundantInlineSpecifier
#ifndef LINKER_H
#define LINKER_H

#include "page_types.h"

/**
 * The kernel's first-level page table, to the primary kernel.
 */
static inline l1_entry_t *kernel_main_ospt0(void) {
    return (l1_entry_t *) 0x80104000;
}

/**
 * The beginning of the first stage / lower half interrupt vector table.
 */
[[gnu::unused]]
extern uint32_t boot_itbl_beg[];

/**
 * The end of the first stage / lower half interrupt vector table.
 */
[[gnu::unused]]
extern uint32_t boot_itbl_end[];

/**
 * The beginning of the second stage / upper half interrupt vector table.
 */
extern uint32_t kernel_itbl_beg[];

/**
 * The end of the second stage / upper half interrupt vector table.
 */
extern uint32_t kernel_itbl_end[];

/**
 * The end of the kernel memory.
 */
extern void *kernel_main_end;

#endif // #ifndef LINKER_H
