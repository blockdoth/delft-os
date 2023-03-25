/**
 * Information exported from the kernel's linker script.
 *
 * This must be kept synchronized with the linker script; it is not possible to
 * directly import data from it, so any changes there must be reflected here
 * (and vice versa).
 */

#ifndef LINKER_H
#define LINKER_H

#include "kernel/page.h"

/**
 * The kernel's first-level page table.
 */
extern l1_entry_t kernel_ospt0[2048];

/**
 * The size of the kernel binary, as a linker symbol.
 */
extern char kernel_binary_size[];

#endif // #ifndef LINKER_H
