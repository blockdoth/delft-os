#include "page.h"
#include "../hardware/mmio.h"
#include "allocator.h"

/**
 * Page table structure that addresses
 * the page table location defined in the
 * os.ld file
 */
l1_page_table_t* l1_page_table = (l1_page_table_t*) L1_PT_LOC;

/**
 * For every mebibyte in the device's ram
 * initialise a page table entry and add it to
 * the page table
 */
void enable_vm() {
    l1_page_table->entries[0] = (l1_entry_t){0};

    // Iterate over the available addresses (i is an address, and not index)
    // and add the corresponding entries to map them.
    for(uint32_t i = 0; i < AVAILABLE_RAM; i += MIB) {
        l1_entry_t entry = (l1_entry_t) {
            .section_entry.type = 2,
            .section_entry.access_perm = 0b01, // access_perm_ext/APX = 0, so | Privileged: Read/write. | User: No Access. (6.5.2)
            .section_entry.base_addr = get_l1_index(i)
        };

        l1_page_table->entries[get_l1_index(VIRTUAL_OFFSET + i)] = entry;
        invalidate_registers();
    }

    // TODO: initialise physical frames
}

/**
 * Map n_mib MB of virtual memory for MMIO
 */
void enable_vm_mmio(uint32_t n_mib) {
    uint32_t mmio_top = MMIO_START;

    // Iterate over the necessary MiB for MMIO (i is a MMIO MiB index, used only to iterate)
    // and add the corresponding entries to map them.
    // The address of the next MiB to map is stored in mmio_top.
    for(uint32_t i = 0; i < n_mib; i++) {
        l1_entry_t entry = (l1_entry_t) {
            .section_entry.type = 2,
            .section_entry.access_perm = 0b01, // access_perm_ext/APX = 0, so | Privileged: Read/write. | User: No Access. (6.5.2)
            .section_entry.base_addr = get_l1_index(mmio_top)
        };

        l1_page_table->entries[get_l1_index(mmio_top)] = entry;
        invalidate_registers();

        mmio_top += MIB;
    }
}

void allocate_l2_table(uint32_t addr, uint32_t access_perm) {
    l1_entry_t* entry = &l1_page_table->entries[get_l1_index(addr)];
    l2_page_table_t* l2_page_table = allocate();

    *entry = (l1_entry_t) {
        .coarse_entry = {
            .type = 1,
            .base_addr = (((uint32_t) l2_page_table) - VIRTUAL_OFFSET) >> 10u,
        }
    };

    // TODO: allocate page
    access_perm = 0;
}

/**
 * Invalidate registers after updating a
 * page table entry
 *
 * See loader/boot.s for more detailed information
 * about the instructions
 */
void invalidate_registers() {
    asm volatile(
        "mov r0, #0x0\n"
        "mcr p15, 0, r0, c7, c7, 0\n"
        "mcr p15, 0, r0, c8, c7, 0\n"
        "mcr p15, 0, r0, c7,c10, 4\n"
    );
}

/**
 * Get the page table index of some address
 * address
 */
uint32_t get_l1_index(uint32_t addr) {
    return addr >> 20u;
}

