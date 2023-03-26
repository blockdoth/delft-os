#ifndef EXCEPTION_H
#define EXCEPTION_H

/**
 * Reset handler is called by the MCU on boot
 * and consists of startup code
 *
 * Located in src/loader/boot.s
 */
extern void handle_reset(void);

/**
 * When an instruction is encountered by neither the processor
 * nor any coprocessor we execute the undefined instruction trap
 *
 * Prints information about the undefined instruction and resumes
 * the program execution by restoring PC to next instruction after
 * the undefined one
 *
 * See section A2.6.3 of the ARM Architecture Reference Manual
 */
void handle_undef_instruction(void);

/**
 * Used to make a syscall that allows a task
 * to gain privileged functions in a controlled
 * way
 */
void handle_software_interrupt(void);

/**
 * Called in case an invalid instruction is being executed
 * Prints debug information and jumps to instruction after
 * invalid instruction
 *
 * More information in ARM Manual A2.6.5
 */
void handle_prefetch_abort(void);

/**
 * Triggered by a data abort exception which is generated
 * when a memory abort is signaled (invalid data)
 *
 * Since MCU does not have a dedicated page fault handler vector
 * this one is used to handle page fault
 * More information in ARM Manual A2.6.6
 */
void handle_page_fault(void);

/**
 * Triggered when an interrupt is raised by asserting the
 * processor IRQ input
 *
 * More information in ARM Manual A2.6.8
 */
void handle_irq(void);

/**
 * Triggered when a fast interrupt is raised by asserting the
 * processor FIQ input
 *
 * Fast interrupts have their own registers so no need
 * for register saving (min overhead)
 * More information in ARM Manual A2.6.9
 */
void handle_fiq(void);

/**
 * Initialises the exception vector table
 * Enables high vector exceptions, maps a page and adds the handlers.
 * 
 * High vectors: Alternative locations for exception vectors. 
 * The high vector address range is near the top of the address space, rather than at the bottom.
 * Exists in both secure and non-secure world without base offset.
 */
void init_vector_table(void);

/**
 * High vector table address
 *
 * For more information look at 2.12.16 (Exception vectors)
 * and ARM Reference manual 2.6.11 (High vectors)
 */
#define HIGH_VECTOR 0xFFFF0000

/**
 * Branch instruction that updates
 * pc = pc + 0x20
 *
 * Used to jump to the corresponding exception
 * handler in the vector table
 */
#define BRANCH_INSTRUCTION 0xe59ff018

#endif
