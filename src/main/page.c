#include "stdlib/format.h"
#include "page.h"
#include "linker.h"
#include "constants.h"
#include "physical_allocator.h"

/**
 * Finds the pointer to l2 page table given a l1 coarse entry
 */
static inline l2_page_table_t *find_l2_table(l1_entry_t *l1_entry) {
    if (l1_entry->type == 1) {
        return (l2_page_table_t *) ((l1_entry->coarse_entry.base_addr << 10) + VIRTUAL_OFFSET);
    }
    // TODO: throw error
    return nullptr;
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

void *allocate_l2_table(uint32_t addr, uint32_t access_perm) {
    l1_entry_t *entry = &kernel_main_ospt0()[get_l1_index(addr)];

    // create l1 entry if missing
    if (entry->type != 1) {
        l2_page_table_t *l2_page_table = allocate_page();
        //clear table
        for (uint32_t *i = (uint32_t *) l2_page_table;
             i < (uint32_t *) l2_page_table + sizeof(l2_page_table_t) / sizeof(uint32_t); i++) {
            *i = 0;
        }
        *entry = (l1_entry_t) {
                .coarse_entry = {
                        .base_addr = ((uint32_t) l2_page_table) >> 10,
                        .domain = 0,
                        .ecc_enabled = 0,
                        .first_sbz = 0,
                        .non_secure = 0,
                        .second_sbz = 0,
                        .type = 1,
                }
        };
    }

    l2_page_table_t *l2_page_table = find_l2_table(entry);
    l2_entry_t *l2entry = &l2_page_table->entries[get_l2_index(addr)];

    if (l2entry->entry != 0) return nullptr;

    page_t *page = allocate_page();
    *l2entry = (l2_entry_t) {
            .small_entry = {
                    .access_perm = access_perm,
                    .access_perm_ext = 0,
                    .base_addr = ((uint32_t) page) >> 12,
                    .bufferable = 0,
                    .cacheable = 0,
                    .execute_never = 0,
                    .not_global = 0,
                    .type = 1,
                    .type_ext = 0,
            }
    };

    invalidate_registers();

    return page;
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
            "mcr p15, 0, %0, c7, c7, 0\n\t"
            "mcr p15, 0, %0, c8, c7, 0\n\t"
            "mcr p15, 0, %0, c7,c10, 4"::"r" (0) : "memory");
}
