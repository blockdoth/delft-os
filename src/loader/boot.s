.equ FIRST_ENTRY, 0x4000 /* First page table entry address */
.equ QEMU_DTB, 0x10000 /* Emulator loads the DTB here */

.global handle_reset

/* More exception handlers to be filled in later when required */
.section .vector, "ax" /* Marked as ALLOC(a), so objcopy can extract it */
b handle_reset /* reset exception - 0x00 */
bl handle_undef_instruction /* undefined instruction exception (+ SMC in user mode) - 0x04 */
b loop /* software interrupt exception (+ SMC in non-user mode) - 0x08 */
b loop /* external prefetch abort and internal prefetch abort - 0x0C */
b handle_page_fault /* external data abort and internal data abort - 0x10 */
.skip 4 /* no exception - 0x14 */
b loop /* interrupt request exception - 0x18 */
b loop /* fast interrupt request exception - 0x1C */

.section .text
handle_reset:
    /* QEMU devicetree loading */
    cmp r2, #0
    bne skip_qemu_dtb
    ldr r2, =QEMU_DTB
skip_qemu_dtb:
    mov r7, r2 /* Save DTB pointer in call-preserved register */

    /* setup stacks for other modes */
    bl setup_stacks

    /* Load first page table entry according to ARM1176JZF-S manual 6.11.2 */
    ldr r0, =FIRST_ENTRY /* Load first entry location in r0 */
    mov r1, #0x0 /* Clear r1 to write page entry to */
    orr r1, #0x2 /* Set ARMv6 page entry type to section - bit 18 is 0 (section 1MB) */
    orr r1, #0x400 /* Set AP to kernel read/write, user read-only, bit 15 (APX) is 0 (kernel read-write) */
    str r1, [r0] /* Store page entry to specified location in memory */

    /* Store 1MB section PTE for first 1MB */
    ldr r0, =__KERNEL_BASE /* Load current kernel base location to r0 */
    lsr r0, #20 /* Calculate index of 1MB section PTE corresponding to kernel base */
    lsl r0, #2 /* PTEs are 32b = 4 * 8b = 4B so we multiply index by 4 to get PTE address */
    ldr r1, =FIRST_ENTRY /* Load first entry offset to r1 */
    add r0, r1, r0 /* Add first entry offset to calculated PTE address */
    mov r1, #0x0 /* Clear r1 to write page entry to */
    orr r1, #0x2 /* Set ARMv6 page entry type to section - bit 18 is 0 (section 1MB) */
    orr r1, #0x400 /* Set AP to kernel read/write, user read-only, bit 15 (APX) is 0 (kernel read-write) */
    str r1, [r0] /* Store page entry to specified location in memory */

    /* mcr: move contents of ARM register to coprocessor register */
    /* Instruction: mcr copr_num, copr_opc, arm_reg, copr_reg, tlb, offset */
    ldr r0, =FIRST_ENTRY /* Load first PTE address into r0 */
    mcr p15, 0, r0, c2, c0, 0 /* Load page table 0 (TTBR0) */
    mcr p15, 0, r0, c2, c0, 1 /* Load page table 1 (TTBR1) */

    /* Specify half-size page tables and 8KiB boundary size so PTE size is 4KiB */
    mov r0, #0x1 /* Load 1 to TTBCR N section to specify boundary size for TTBR0 to 8KiB */
    mcr p15, 0, r0, c2, c0, 2 /* Write TTBCR value (page walk enabled by default) */

    /* Configure registers to enable MMU */
    mov r0, #0x0 /* Clear register r0 */
    mcr p15, 0, r0, c7, c7, 0 /* Invalidate caches (CP15 c7) */
    mcr p15, 0, r0, c8, c7, 0 /* Invalidate translation look-aside buffer (CP15 c8) */
    mcr p15, 0, r0, c7,c10, 4 /* Set data sync barrier */

    /* Set domains */
    mov r2, 0x01 /* Client permissions - accesses are checked against TLB entry AP */
    mcr p15, 0, r2, c3, c0, 0 /* Write domain access control register */

    /* Interact with control register to enable MMU (manual section 3.2.7)*/
    mrc p15, 0, r3, c1, c0, 0 /* Read control register into r3 */
    orr r3, #0x800000 /* Disable access control on sub-pages */
    orr r3, r3, #0x1 /* Set MMU bit to enable */
    mcr p15, 0, r3, c1, c0, 0 /* Write updated coprocessor control register */

    ldr r11, =KERNEL_STACK_TOP /* set frame pointer to point to stack space start */
    ldr r13, =KERNEL_STACK_TOP /* set stack pointer to point to stack space */

    /* calling C function: `start(42)` */
    mov r0, #42
    push {r0}
    mov r2, r7 /* Restore DTB pointer */
    bl main

loop:
    b loop

handle_page_fault:
    b handle_page_fault
