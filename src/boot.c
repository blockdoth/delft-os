/**
 * The bootloader.
 *
 * When the CPU starts executing, it begins with the bootloader code defined
 * here.  The bootloader's job is to setup an environment that the kernel C code
 * can execute in.  Most importantly, page tables need to be set up so that the
 * kernel code is relocated to the higher 2 GiB of virtual memory (see 'mmu.h').
 */

#include <stdbool.h>
#include <stddef.h>

#include "linker.h"
#include "page.h"

/**
 * The interrupt vector table.
 *
 * The table is defined as a sequence of individual 32-bit instructions, each of
 * which corresponds to a certain interrupt and is called at its occurrence.  As
 * instruction-level control is necessary, this is defined as a "naked" function
 * and implemented using basic assembly.
 */
__attribute__((naked))
__attribute__((section(".itbl")))
void vector_table(void) {
    // Reset Exception
    asm("b handle_reset");
    // Undefined Instruction Exception
    asm("b handle_undef_instruction");
    // Software Interrupt Exception
    asm("b handle_software_interrupt");
    // External/Internal Prefetch Abort
    asm("b handle_prefetch_abort");
    // External/Internal Data Abort
    asm("b handle_page_fault");
    // No exception
    asm("nop");
    // Interrupt Request Exception
    asm("b handle_irq");
    // Fast Interrupt Request Exception
    asm("b handle_fiq");
}

/**
 * A handler for unknown or unhandled exceptions.
 *
 * This simply loops forever.
 */
[[noreturn]]
void handle_unknown(void) {
    while (true) asm("nop");
}

/**
 * The reset handler.
 *
 * This function is the first code to execute after boot.  At this time, because
 * no stack is available, C code cannot be executed; this function sets up stack
 * space, calls kboot() for performing the main bootloader work, and then jumps
 * to kmain() which is the start of the primary kernel code.
 */
[[noreturn]]
__attribute__((naked))
__attribute__((section(".boot")))
void handle_reset(void) {
    // Setup stacks for the various processor modes.
    asm("ldr sp, =kernel_boot_stack_top");
    asm("cps #27"); // Undefined Mode
    asm("ldr sp, =kernel_udef_stack_top");
    asm("cps #23"); // Abort Mode
    asm("ldr sp, =kernel_intr_stack_top");
    asm("cps #17"); // Fast Interrupt Mode
    asm("ldr sp, =kernel_abrt_stack_top");
    asm("cps #18"); // Interrupt Mode
    asm("ldr sp, =kernel_fint_stack_top");
    asm("cps #19"); // Kernel/Supervisor Mode

    // Initialize the frame pointer.
    //
    // This is helpful for backtraces, should we ever support them.
    asm("mov fp, sp");

    // On the RPi, the 'r2' register stores the (physical) address of the device
    // tree binary, used for retrieving information about the hardware.  We pass
    // it to kmain() so that it can be processed appropriately.
    asm("mov r7, r2");

    // Call the bootloader's C code.
    asm("bl kboot");

    // Adjust the stack pointer to switch to the higher half of memory.
    asm("ldr sp, =kernel_main_stack_top");

    // Jump to the primary kernel code.
    //
    // Because the kernel's main address is such a large value, and is so far
    // away from the current position, the assembler stores the address in a
    // temporary word associated with a relocation, then loads from there.  If
    // this assembly were written as a branch instruction, the assembler would
    // branch to a thunk function which would perform the load instead.  Writing
    // the load out explicitly eliminates the thunk.
    asm("mov r0, r7");
    asm("ldr pc, =kmain");
}

/**
 * The bootloader's main routine.
 *
 * This will setup paging so that the kernel is available both at its current
 * location and in the higher 2 GiB of virtual memory.  This ensures that both
 * the bootloader (which assumes placement at the current location) and the main
 * kernel code can run.  Once the main kernel is launched, the lower mapping is
 * removed.
 */
__attribute__((used))
__attribute__((section(".boot")))
void kboot(void) {
    // Setup the kernel's first-level page table as an identity map.  It will
    // get used as the table for both the higher and lower 2 GiB, so that the
    // kernel will be exposed in the lower and higher halves simultaneously.
    for (size_t i = 0; i < 2048; i++) {
        // NOTE: Each iteration, and each entry, represents 1 MiB.
        kernel_ospt0[i] = (l1_entry_t) {
            .section_entry = {
                .base_addr = i,
                .type = 0b10,
                // Privileged: Read/Write, Unprivileged: No Access
                .access_perm = 0b01,
                .access_perm_ext = 0b0,
            },
        };
    }

    // Configure the MMU to split the virtual address space into two halves: one
    // for userspace programs, and the other for the kernel.
    asm volatile ("mcr p15, 0, %0, c2, c0, 2" :: "r" (0x01));

    // Configure the MMU to use the newly-initialized page table for both the
    // higher and lower halves of memory.
    asm volatile ("mcr p15, 0, %0, c2, c0, 0" :: "r" (&kernel_ospt0[0]));
    asm volatile ("mcr p15, 0, %0, c2, c0, 1" :: "r" (&kernel_ospt0[0]));

    // Flush data before the MMU is enabled.
    asm volatile (
        "mcr p15, 0, %0, c7,  c7, 0\n\t" // Invalidate caches
        "mcr p15, 0, %0, c8,  c7, 0\n\t" // Invalide the TLB
        "mcr p15, 0, %0, c7, c10, 4" // Synchronize "data"
        :: "r" (0));

    // Require domain accesses to satisfy page-configured permissions.
    asm volatile ("mcr p15, 0, %0, c3, c0, 0" :: "r" (1));

    // Enable the MMU.
    uint32_t cr;
    asm volatile ("mrc p15, 0, %0, c1, c0, 0" : "=r" (cr));
    cr &= ~(1UL << 29); // Force the use of configured access permissions.
    cr |=   1UL <<  1;  // Enable the MMU.
    asm volatile ("mcr p15, 0, %0, c1, c0, 0" :: "r" (cr));
}
