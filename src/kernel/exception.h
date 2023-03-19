#ifndef EXCEPTION_H
#define EXCEPTION_H

/**
 * When an instruction is encountered by neither the processor
 * nor any coprocessor we execute the undefined instruction trap
 *
 * Prints information about the undefined instruction and resumes
 * the program execution by restorng PC to next instruction after
 * the undefined one
 *
 * See section A2.6.3 of the ARM Architecture Reference Manual
 */
void handle_undef_instruction();

void handle_software_interrupt();

void handle_prefetch_abort();

void handle_page_fault();

void handle_irq();

void handle_fiq();

/**
 * Initiliazes the exception vector table
 * Enables high vector exceptions, maps a page and adds the handlers.
 * 
 * High vectors: Alternative locations for exception vectors. 
 * The high vector address range is near the top of the address space, rather than at the bottom.
 */
void init_vector_table();

/**
 * For more information look at 2.12.16 Exception vectors
 */
#define HIGH_VECTOR 0xFFFF0000

#endif
