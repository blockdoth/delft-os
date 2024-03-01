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

#include "page.h"

/**
 * The kernel's first-level page table, to the bootloader.
 */
static inline l1_entry_t *kernel_boot_ospt0(void) {
    return (l1_entry_t *) 0x00104000;
}

/**
 * The kernel's first-level page table, to the primary kernel.
 */
static inline l1_entry_t *kernel_main_ospt0(void) {
    return (l1_entry_t *) 0x80104000;
}

/**
 * The beginning of the interrupt vector table.
 */
extern uint32_t kernel_itbl_beg[];

/**
 * The end of the interrupt vector table.
 */
extern uint32_t kernel_itbl_end[];

#endif // #ifndef LINKER_H
