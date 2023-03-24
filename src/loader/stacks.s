.section .bss
.global KERNEL_STACK_TOP
KERNEL_STACK_START:
    .space 0x10000 // 64 KiB
KERNEL_STACK_TOP:

/* Undefined mode is entered when an undefined instruction exception occurs. */
UND_STACK_START:
    .space 0x1000 // 4 KiB
UND_STACK_TOP:

/* Abort mode is entered when a prefetch/data abort exception is raised. */
ABT_STACK_START:
    .space 0x1000 // 4 KiB
ABT_STACK_TOP:

/* IRQ mode is entered when an interrupt is being serviced (interrupt exception). */
IRQ_STACK_START:
    .space 0x1000 // 4 KiB
IRQ_STACK_TOP:

/* FIQ mode is entered when a fast interrupt is being serviced */
FIQ_STACK_START:
    .space 0x1000
FIQ_STACK_TOP:


.section .text
/* For more information 2.10.7 The control bits -> Mode bits */
.equ UserMode, 0b10000 /* User mode is the usual ARM program execution state, and is used for executing most application programs */
.equ FIQMode, 0b10001 /* Fast interrupt (FIQ) mode is used for handling fast interrupts */
.equ IRQMode, 0b10010 /* Interrupt (IRQ) mode is used for general-purpose interrupt handling */
.equ SupervisorMode, 0b10011 /* Supervisor mode is a protected mode for the OS */ /* Kernel mode */
.equ AbortMode, 0b10111 /* Abort mode is entered after a data abort or prefetch abort */
.equ UndefinedMode, 0b11011 /* Undefined mode is entered when an undefined instruction exception occurs */
.equ SystemMode, 0b11111 /* System mode is a privileged user mode for the OS */
.equ SecureMode, 0b10110 /* Secure Monitor mode is a Secure mode for the TrustZone Secure Monitor code */

.global setup_stacks
setup_stacks:

    /* setup Undefined mode stack */
    cps #UndefinedMode /* enter Undefined mode */
    ldr r13, =UND_STACK_TOP /* set stack pointer to Undefined mode stack top */

    /* Setup Abort mode stack */
    cps #AbortMode /* Enter Abort mode */
    ldr r13, =ABT_STACK_TOP /* Set stack pointer to Abort mode stack top */

    /* Setup Interrupt mode stack */
    cps #IRQMode /* Enter Interrupt mode */
    ldr r13, =IRQ_STACK_TOP /* Set stack pointer to Interrupt mode stack top */

    /* Setup Fast interrupt mode stack */
    cps #FIQMode /* Enter Fast interrupt mode */
    ldr r13, =FIQ_STACK_TOP /* Set stack pointer to FIQ mode stack top */

    cps #SupervisorMode /* switch back to Kernel/Supervisor mode */

    bx lr /* Return from setup function */
