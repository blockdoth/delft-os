#include "../page_types.h"

/**
 * The kernel's first-level page table, to the bootloader.
 */
static inline l1_entry_t *kernel_boot_ospt0(void);

/** Generic exception handler during boot */
void handle_boot_exception(void);
/** IRQ handler during boot */
void handle_irq_boot(void);
/** Fast IRQ hander during boot */
void handle_fiq_boot(void);
/** Page fault hander during boot */
void handle_page_fault_boot(void);
