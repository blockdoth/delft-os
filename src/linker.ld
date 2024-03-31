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
     * as converted from the linked ELF file.  We require that the binary takes
     * up 1 MiB or less of storage space.
     */
    binary : o = 0x00000000, l = 0x00010000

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
    higher : o = 0x80000000, l = 0x80000000
}

OUTPUT_ARCH(scriptfile)

SECTIONS {
    /**
     * The interrupt vector table is placed at the beginning of the binary, as
     * that is where the firmware expects it to be upon loading.
     *
     * DEPRECATED:
     * ~~ Later, it will be copied to the higher vector table location 0xFFFF0000.
     * As such, it must be kept position-independent. ~~
     * The first stage and second stage boot now have independent vector tables.
     */
    .boot_itbl : {
        boot_itbl_beg = . ;
        *( .boot_itbl )
        boot_itbl_end = . ;
    } >atboot AT>binary

    /**
     * The bootloader code runs at this initial memory location, but it will
     * setup virtual memory so that the primary kernel code runs in the higher
     * 2 GiB of virtual memory.  As such, it needs to be explicitly separated.
     * We have thusfar been unable to select specific files in here (boot.c.o).
     * It is unclear why this doesn't work, but marking functions with gnu::section.
     * in the source files works too.
     */
    .boot : {
        *( .boot    .boot.* )
    } >atboot AT>binary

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
     * The kernel interrupt table
     */
    .kernel_itbl : {
        kernel_itbl_beg = . ;
        *( .kernel_itbl )
        kernel_itbl_end = . ;
    } >higher AT>binary

    /**
     * Set the corrext .text sections
     */
    .text   : {
        *( .text    .text.*  )
    } >higher AT>binary

    /**
     * Regular ELF sections doing regular things.
     */
    .rodata : { *( .rodata .rodata.* ) } >higher AT>binary
    .data   : { *( .data   .data.*   ) } >higher AT>binary
    .bss    : {
        *( .bss    .bss.*    )
        bss_end = .;
    } >higher AT>binary


    kernel_main_end = .;

    /**
     * C compilers for ARM generate a special section containing exception
     * handling information, and there is no easy way to disable it in Clang.
     * As such, we're forced to explicitly discard it here (if we don't mention
     * it here, it gets stored at the beginning of the binary, forcing the IVT
     * out of the way).
     */
    /DISCARD/ : { *( .ARM.exidx .ARM.exidx.* ) }
}
