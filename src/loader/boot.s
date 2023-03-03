.global reset_handler

/* More exception handlers to be filled in later when required */
.section .vector, "ax" /* Marked as ALLOC(a), so objcopy can extract it */
b reset_handler /* reset exception - 0x00 */
b loop /* undefined instruction exception (+ SMC in user mode) - 0x04 */
b loop /* software interrupt exception (+ SMC in non-user mode) - 0x08 */
b loop /* external prefetch abort and internal prefetch abort - 0x0C */
b page_fault_handler /* external data abort and internal data abort - 0x10 */
.skip 4 /* no exception - 0x14 */
b loop /* interrupt request exception - 0x18 */
b loop /* fast interrupt request exception - 0x1C */

.section .text
reset_handler:
    ldr r11, =stack_start /* set frame pointer to point to stack space start */
    ldr r13, =stack_start /* set stack pointer to point to stack space */

    /* calling C function: `main(42)` */
    mov r0, #42
    bl main
loop:
    b loop

page_fault_handler:
    b page_fault_handler

/* Allocate temporary stack space */
.section .stack, "aw" /* Allocate, write flags */
.skip 4096 /* 4KB */
stack_start:
