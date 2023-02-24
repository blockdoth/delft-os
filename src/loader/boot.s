.global reset_handler

/* More exception handlers to be filled in later when required */
.section .vector, "ax" /* Marked as ALLOC(a), so objcopy can extract it */
b reset_handler /* reset exception - 0x00 */
b loop /* undefined instruction exception (+ SMC in user mode) - 0x04 */
b loop /* software interrupt exception (+ SMC in non-user mode) - 0x08 */
b loop /* external prefetch abort and internal prefetch abort - 0x0C */
b loop /* external data abort and internal data abort - 0x10 */
.skip 4 /* no exception - 0x14 */
b loop /* interrupt request exception - 0x18 */
b loop /* fast interrupt request exception - 0x1C */

.section .text
reset_handler:
    /*TODO: jump to C code*/
    ldr r13, =stack_start /* set stack pointer to point to stack space */
    mov r4, #13
    push {r4}
    pop {r0}
    mov r1, #37
    mov r2, #0
    add r2, r1, r0
loop:
    b loop

/* Allocate temporary stack space */
.section .stack, "aw" /* Allocate, write flags */
.skip 4096 /* 4KB */
stack_start:
