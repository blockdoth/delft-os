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

#include "boot.h"
#include "../page_types.h"


/**
 * The interrupt vector table.
 *
 * The table is defined as a sequence of individual 32-bit instructions, each of
 * which corresponds to a certain interrupt and is called at its occurrence.  As
 * instruction-level control is necessary, this is defined as a "naked" function
 * and implemented using basic assembly.
 *
 * The first thing that the OS does is trigger the reset exception which calls handle_reset() in .boot
 * kickstarting the boot process
 *
 * Once virtual memory is initalized a separate interrupt vector table is used by the OS.
 * This one is just used for the first boot step.
 */
[[gnu::used, gnu::naked]]
[[gnu::section(".itbl_boot")]]
void boot_vector_table(void) {
    // Reset Exception
    asm("b handle_reset");
    // Undefined Instruction Exception
    asm("ldr pc, =handle_boot_exception");
    // Software Interrupt Exception
    asm("ldr pc, =handle_boot_exception");
    // External/Internal Prefetch Abort
    asm("ldr pc, =handle_boot_exception");
    // External/Internal Data Abort
    asm("ldr pc, =handle_page_fault_boot");
    // No exception
    asm("nop");
    // Interrupt Request Exception
    asm("ldr pc, =handle_irq_boot");
    // Fast Interrupt Request Exception
    asm("ldr pc, =handle_fiq_boot");
}

[[gnu::used, gnu::naked]]
[[gnu::section(".itbl_kern")]]
void kern_vector_table(void) {
    // Reset Exception
    asm("b handle_reset");
    // Undefined Instruction Exception
    asm("ldr pc, =handle_undef_instruction");
    // Software Interrupt Exception
    asm("ldr pc, =handle_software_interrupt");
    // External/Internal Prefetch Abort
    asm("ldr pc, =handle_prefetch_abort");
    // External/Internal Data Abort
    asm("ldr pc, =handle_page_fault");
    // No exception
    asm("nop");
    // Interrupt Request Exception
    asm("ldr pc, =handle_irq");
    // Fast Interrupt Request Exception
    asm("ldr pc, =handle_fiq");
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
[[gnu::used, gnu::naked]]
[[gnu::section(".boot")]]
void handle_reset(void) {
    // Setup stacks for the various processor modes.
    asm("cps #27"); // Undefined Mode
    asm("ldr sp, =0x80102000");
    asm("cps #23"); // Abort Mode
    asm("ldr sp, =0x80102800");
    asm("cps #17"); // Fast Interrupt Mode
    asm("ldr sp, =0x80103000");
    asm("cps #18"); // Interrupt Mode
    asm("ldr sp, =0x80103800");
    asm("cps #19"); // Kernel/Supervisor Mode
    asm("ldr sp, =0x00100000");

    // =========================================
    // From this point onwards we can use C code
    // =========================================

    // Initialize the frame pointer.
    // This is helpful for backtraces, should we ever support them.
    asm("mov fp, sp");

    // On the RPi, the 'r2' register stores the (physical) address of the device
    // tree binary, used for retrieving information about the hardware.  We pass
    // it to kmain() so that it can be processed appropriately.
    asm("mov r7, r2");

    // Call the bootloader's C code.
    asm("bl kboot");
    // Note, r7 doesnt get touched during this call

    // Adjust the stack pointer to switch to the higher half of memory.
    // TODO figure out why this number specifically
    asm("ldr sp, =0x80100000");
    asm("mov fp, sp");

    // Jump to the primary kernel code.
    //
    // Because the kernel's main address is such a large value, and is so far
    // away from the current position, the assembler stores the address in a
    // temporary word associated with a relocation, then loads from there.  If
    // this assembly were written as a branch instruction, the assembler would
    // branch to a thunk function which would perform the load instead.  Writing
    // the load out explicitly eliminates the thunk.
    asm("mov r0, r7"); // TODO figure out what happens with the device tree in kmain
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
[[gnu::used]]
[[gnu::section(".boot")]]
void kboot(void) {
    // Setup the kernel's first-level page table as a half-and-half identity map
    // (so that both the low and high 2 GiB of memory point to the low 2 GiB of
    // physical memory).
    for (size_t i = 0; i < 4096; i++) {
        // NOTE: Each iteration, and each entry, represents 1 MiB.
        kernel_boot_ospt0()[i] = (l1_entry_t) {
            .section_entry = {
                .base_addr = i % 2048,
                .type = 0b10,
                // Privileged: Read/Write, Unprivileged: No Access
                .access_perm = 0b01,
                .access_perm_ext = 0b0,
            },
        };
    }
    // === Instructions ===
    // the mcr and mrc instructions are used to transfer data between general purpose registers and coprocessors register
    // mcr -> Move to Coprocessor from ARM Register
    // mrc -> Move to ARM Register from Coprocessor
    //
    // Usage:
    // mcr/mrc {cond} P15,<Opcode_1>,<Rd>,<CRn>,<CRm>,<Opcode_2>
    // -CRn         specifies the coprocessor register to access
    // -Opcode_1    value of ^
    // -CRm         specifies the operational register
    // -Opcode_2    value of ^
    // -Rd          #TODO
    //
    // Ref: "ARM1176JZF-S Technical Reference Manual -H3.1.10 p144"
    //      "https://developer.arm.com/documentation/ddi0464/d/BABHBIDJ"

    // The next 3 asm instructions differ only on CRn
    // CRn = 0 -> Addresses ttbr0, which is the page table for userspace
    // CRn = 1 -> Addresses ttbr1, which is the page table for kernelspace
    // CRn = 2 -> Addresses ttbcr, which controls the tlb

    // === Set page tables ===
    // Configure the MMU to use the newly-initialized page table for both user and kernel space
    // kernel_boot_ospt0() returns the address of this table
    asm volatile ("mcr p15, 0, %0, c2, c0, 0" :: "r" (kernel_boot_ospt0())); // Kernel space
    asm volatile ("mcr p15, 0, %0, c2, c0, 1" :: "r" (kernel_boot_ospt0())); // User space

    // === Split page tables ===
    // Configure the MMU to split the virtual address space into two halves:
    // one for userspace programs, and the other for the kernel.
    // Specifies that the first 2048 entries should be reserved for ttbr0 (kernel space) and the rest for user space
    // This makes user and kernel space the same, because the top 2048 entries
    // are mapped to the bottom half in the page table
    // Ref: "ARM1176JZF-S Technical Reference Manual 6.12.1 p360"
    asm volatile ("mcr p15, 0, %0, c2, c0, 2" :: "r" (0x01));

    // === Prep MMU ===
    // Flush data before the MMU is enabled.
    asm volatile (
        "mcr p15, 0, %0, c7,  c7, 0\n\t"    // Invalidate instruction and data caches
        "mcr p15, 0, %0, c8,  c7, 0\n\t"    // Invalidates the TLB
        "mcr p15, 0, %0, c7, c10, 4"        // Data Synchronization Barrier operation
        :: "r" (0));

    // === Set Perms ===
    // Require domain accesses to satisfy page-configured permissions.
    asm volatile ("mcr p15, 0, %0, c3, c0, 0" :: "r" (1));  // Domain Access Control Register

    // === Enable the MMU ===
    uint32_t cr;
    // Retrieves the configuration bit flags from the coprocessor
    asm volatile ("mrc p15, 0, %0, c1, c0, 0" : "=r" (cr)); //  System Control Register
    cr |= 1UL << 23; // Sets 23th bit high      Forces the use of configured access permissions. #TODO figure out why we do this
    cr |= 1UL <<  0; // Sets first bit high     Enables the MMU.
    // Writes the new config back to the coprocessor
    asm volatile ("mcr p15, 0, %0, c1, c0, 0" :: "r" (cr) : "memory");
}

/**
 * The kernel's first-level page table, to the bootloader.
 */
[[clang::optnone]]
[[gnu::section(".boot")]]
static inline l1_entry_t *kernel_boot_ospt0(void) {
    return (l1_entry_t *) 0x00104000;
}

/**
 * This function is called when an exception occurs during the boot process
 */
[[clang::optnone]]
[[gnu::used]]
[[gnu::interrupt("ABORT")]]
[[gnu::interrupt("UNDEF")]]
[[gnu::section(".boot")]]
void handle_boot_exception(void) {
    int i = 0xfffff; // just a bad timeout. GCC, please don't optimize.
    while((i--) > 0) {
        asm volatile ("nop");
    }
    handle_reset(); // reboot
}

[[clang::optnone]]
[[gnu::used]]
[[gnu::interrupt("ABORT")]]
[[gnu::section(".boot")]]
void handle_page_fault_boot(void) {
    // We got a page fault...
    while(true) {
        asm volatile ("nop");
    }
}

/**
 * IRQ handler during the boot process
 */
[[gnu::used]]
[[gnu::interrupt("IRQ")]]
[[gnu::section(".boot")]]
void handle_irq_boot(void) {
    // No idea how you should handle an IRQ during boot. Probably just ignore it.
    // TODO: figure out how to clear IRQ and continue booting.
    return;
}

[[gnu::used]]
[[gnu::interrupt("FIQ")]]
[[gnu::section(".boot")]]
void handle_fiq_boot(void) {
    // TODO: firgure out if we need this during boot
    // You can select exactly one interrupt to be a fast-interrupt.
    // To do this, set the FIQ register according to the manual
    // (BCM2835 ARM Peripherals, 7.5 Interrupts, FIQ Register).
}
