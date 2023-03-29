/**
 * The DOS linker script.
 *
 * This script combines and organizes code and data from the various object
 * files.  It ensures that the interrupt vector table and initial bootloader are
 * placed at the beginning of the kernel binary, and that the rest of the kernel
 * code assumes it is located in the higher-half of RAM.
 *
 * See 'info ld' to learn about the linker script format.
 *
 * Information from this file is exported to 'linker.h'; ensure that the two are
 * synchronized, so that any changes made in one are reflected in the other.
 */

/**
 * In order to get the linker to output the various sections where we need them
 * to go, we describe the different sections of memory that the loader should
 * worry about here.
 */
MEMORY {
    /**
     * The 'binary' memory region describes how the kernel binary is organized
     * as converted from the linked ELF file.
     */
    binary : o = 0x00000000, l = 0x00040000

    /**
     * The 'atboot' memory region describes where the kernel binary is initially
     * loaded by the hardware.
     */
    atboot : o = 0x00000000, l = 0x00040000

    /**
     * The 'higher' memory region describes the higher 2 GiB of virtual memory,
     * where the primary kernel code will reside.  The addresses are offset by
     * 0x8000 so that the kernel lies at the same offset within the higher and
     * lower 2 GiB during bootup, allowing the bootloader to use the same page
     * table for both halves.
     */
    higher : o = 0x80000000, l = 0x7FFF8000
}

SECTIONS {
    /**
     * The interrupt vector table is placed at the beginning of the binary, as
     * that is where the firmware expects it to be upon loading.
     *
     * Later, it will be copied to the higher vector table location 0xFFFF0000.
     * As such, it must be kept position-independent.
     */
    .itbl : {
        kernel_itbl_beg = . ;
        *( .itbl )
        kernel_itbl_end = . ;
    } >atboot AT>binary

    /**
     * The bootloader code runs at this initial memory location, but it will
     * setup virtual memory so that the primary kernel code runs in the higher
     * 2 GiB of virtual memory.  As such, it needs to be explicitly separated.
     */
    .boot : { *( .boot ) } >atboot AT>binary

    /**
     * The end of the bootloader code.
     */
    .boot.end : {} >atboot AT>binary

    kernel_main_off = 0x80000000 + LOADADDR( .boot.end );

    /**
     * The beginning of the primary kernel code.
     */
    .main.beg kernel_main_off (NOLOAD) : {} >higher

    /**
     * Regular ELF sections doing regular things.
     */
    .text   : { *( .text    .text.*  ) } >higher AT>binary 
    .rodata : { *( .rodata .rodata.* ) } >higher AT>binary
    .data   : { *( .data   .data.*   ) } >higher AT>binary
    .bss    : { *( .bss    .bss.*    ) } >higher AT>binary

    /**
     * A dummy section used for calculating the size of the kernel binary.
     */
    .main.end : {} >higher AT>binary

    /**
     * The kernel's stacks.
     *
     * This needs to be pre-allocated because it is used by the bootloader, and
     * at that time no page frame allocator is available.
     *
     * This is determined here as we want to allocate it next to the kernel
     * binary; it's easiest to figure it out right here.
     */
    .stack (NOLOAD) : ALIGN(4096) {
        . += 8192 ;
        kernel_boot_stack_top = . - 0x80000000 ;
        kernel_main_stack_top = . ;
        . += 2048 ;
        kernel_udef_stack_top = . ;
        . += 2048 ;
        kernel_intr_stack_top = . ;
        . += 2048 ;
        kernel_abrt_stack_top = . ;
        . += 2048 ;
        kernel_fint_stack_top = . ;
    } >higher AT>binary

    /**
     * The kernel's first-level page table.
     *
     * This needs to be pre-allocated because it is used by the bootloader, and
     * at that time no page frame allocator is available.
     *
     * This is determined here as we want to allocate it next to the kernel
     * binary; it's easiest to figure it out right here.
     */
    .ospt0 (NOLOAD) : ALIGN(16384) {
        kernel_ospt0 = . ;
        . += 16384 ;
    } >atboot AT>binary

    /**
     * We need to know the size of the kernel because we need to allocate space
     * around it when it is loaded into RAM, so we remember it here.
     */
    kernel_binary_size = ALIGN(LOADADDR( .main.end ), 1024 * 1024);

    /**
     * C compilers for ARM generate a special section containing exception
     * handling information, and there is no easy way to disable it in Clang.
     * As such, we're forced to explicitly discard it here (if we don't mention
     * it here, it gets stored at the beginning of the binary, forcing the IVT
     * out of the way).
     */
    /DISCARD/ : { *( .ARM.exidx .ARM.exidx.* ) }
}
