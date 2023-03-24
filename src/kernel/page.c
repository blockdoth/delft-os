#include "page.h"
#include "../hardware/mmio.h"
#include "../stdlib/format.h"
#include "physical_allocator.h"

/**
 * Finds the pointer to l2 page table given a l1 coarse entry
 */
static inline l2_page_table_t* find_l2_table(l1_entry_t * l1_entry) {
    if (l1_entry->type == 1) {
        return (l2_page_table_t*) ((l1_entry->coarse_entry.base_addr << 10) + VIRTUAL_OFFSET);
    } else { 
        // TODO: throw error
        return 0;
    }
}

/**
 * Get the page table index of some address
 * address
 */
static inline uint32_t get_l1_index(uint32_t addr) {
    return addr >> 20;
}

/**
 * Get the l2 page table index of some address
 * address
 */
static inline uint32_t get_l2_index(uint32_t addr) {
    return (addr & 0x000FF000) >> 12;
}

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
    /*l1_page_table->entries[0] = (l1_entry_t){0};*/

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

void* allocate_l2_table(uint32_t addr, uint32_t access_perm) {
    l1_entry_t* entry = &l1_page_table->entries[get_l1_index(addr)];

    // create l1 entry if missing
    if (entry->type == 0) {
        l2_page_table_t* l2_page_table = (l2_page_table_t*) allocate_page();
        *entry = (l1_entry_t) {
            .coarse_entry = {
                .type = 1,
                .base_addr = (((uint32_t)l2_page_table) - VIRTUAL_OFFSET) >> 10,
            }
        };
    }

    // if l1 entry is coarse or has been just created
    if (entry->type == 1) {
         l2_page_table_t* l2_page_table  = find_l2_table(entry);
         l2_entry_t* entry = &l2_page_table->entries[get_l2_index(addr)];

         if (entry->entry != 0) {
            return 0;
         }

         page_t* page = allocate_page();
         *entry = (l2_entry_t) {
            .small_entry = {
                .execute_never = 0,
                .type = 1,
                .access_perm_ext = 0,
                .not_global = 0,
                .bufferable = 0,
                .cacheable = 0,
                .access_perm = access_perm,
                .base_addr = ((uint32_t)page - VIRTUAL_OFFSET) >> 12
            }
         };

         return page;
    }

    // l1 entry is either section or reserved, we can't allocate a page there
    return 0;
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