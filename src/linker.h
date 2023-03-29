/**
 * Information exported from the kernel's linker script.
 *
 * This must be kept synchronized with the linker script; it is not possible to
 * directly import data from it, so any changes there must be reflected here
 * (and vice versa).
 */

#ifndef LINKER_H
#define LINKER_H

#include "page.h"
#include "stdlib/types.h"

/**
 * The kernel's first-level page table.
 */
extern l1_entry_t kernel_ospt0[4096];

/**
 * The size of the kernel binary, as a linker symbol.
 */
extern char kernel_binary_size[];

/**
 * The beginning of the interrupt vector table.
 */
extern uint32_t kernel_itbl_beg[];

/**
 * The end of the interrupt vector table.
 */
extern uint32_t kernel_itbl_end[];

#endif // #ifndef LINKER_H
