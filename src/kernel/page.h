#ifndef PAGE_H
#define PAGE_H

#include "stdint.h"

/**
 * Use 8KB half-half page table (manual 6.12.1):
 *
 * Higher half defines kernel space
 * Lower half defines user space
 */
#define L1_TABLE_SIZE 0x800

/**
 * A second-level page table has 256 entries, 
 * corresponding to 1MiB memory with 4KiB entires  
 */
#define L2_TABLE_SIZE 0x100

// MiB multiplier
#define MIB (1024u * 1024u)

// Virtual memory offset
// TODO: get from linker
#define VIRTUAL_OFFSET 0x80000000

// Physical page table location
// TODO: get from global boot.s
#define PHYSICAL_PT_LOC 0x4000

// Available memory
#define AVAILABLE_RAM (512 * MIB)

// Location of virtual table
#define L1_PT_LOC (VIRTUAL_OFFSET + PHYSICAL_PT_LOC)

/**
 * First-level descriptors
 *
 * Both entries are defined by an integer entry and
 * have their two LSBs as their type
 */
typedef union {

    // Entry representation in memory
    uint32_t entry;
    
    /**
     * Entry type
     *
     * 00: translation fault
     * 01: coarse entry referencing l2_entry
     * 10 with S=0: section entry referencing 1MB
     * 10 with S=1: supersection entry referencing 16MB
     * 11: translation fault
     */
    uint32_t type : 2;

    struct {

        uint32_t type : 2;

        // Should be zero
        uint32_t first_sbz : 1;

        // If memory region is in non-secure domain
        uint32_t non_secure : 1;

        // Should be zero
        uint32_t second_sbz : 1;

        // Domain (user, kernel)
        uint32_t domain : 4;

        // Error correction code enabled, not suppoprted by ARM1176JZF-S
        uint32_t ecc_enabled : 1;

        // L2 PTE base address
        uint32_t base_addr: 22;

    } coarse_entry;

    struct {

        uint32_t type : 2;

        // If region is bufferable
        uint32_t bufferable : 1;

        // If region is cacheable
        uint32_t cacheable : 1;

        // Memory region data never to be executed
        uint32_t execute_never : 1;

        // Domain (user, kernel)
        uint32_t domain : 4;

        // Error correction code enabled, not supported by ARM1176JZF-S
        uint32_t ecc_enabled : 1;

        // Access permission bits (manual section 6.5.2)
        uint32_t access_perm : 2;

        // Memory type (manual section 6.6.1)
        uint32_t type_ext : 3;

        // 1 if read-only, 0 if read-write
        uint32_t access_perm_ext : 1;

        // Shared between processes
        uint32_t shared : 1;

        // Translation is marked as (non-)global in TLB
        uint32_t not_global : 1;

        // For section should be 0
        uint32_t supersection : 1;

        // Memory domain: secure or non-secure
        uint32_t non_secure : 1;

        // Memory section base address
        uint32_t base_addr : 12;

    } section_entry;

} l1_entry_t;

/**
 * Second-level descriptors (pointing to memory)
 *
 * Entries are stored in memory as an integer with
 * outlined bit structure where the two LSBs indicate their type
 */
typedef union {
    
    // Entry as stored in memory
    uint32_t entry;

    /**
     * Entry type
     *
     * 00: translation fault
     * 01: large page 64KB
     * 1X: extended small page 4KB
     */
    uint32_t type : 2;

    struct {

        uint32_t type : 2;

        // Memory region is bufferable
        uint32_t bufferable : 1;

        // Memory region is cacheable
        uint32_t cacheable : 1;

        // Access permissions (manual 6.5.2)
        uint32_t access_perm : 2;

        // Should be zero
        uint32_t reserved_bits : 3;

        // 1 if read-only, 0 if read-write (default)
        uint32_t access_perm_ext : 1;

        // Shared between processes
        uint32_t shared : 1;
        
        // Not process-specific
        uint32_t not_global : 1;

        // Type extension (manual 6.6.1)
        uint32_t type_ext : 3;

        // Memory region never to be executed
        uint32_t execute_never : 1;

        // Memory region base address
        uint32_t base_addr : 16;

    } large_entry;

    struct {

        // Memory region never to be executed
        uint32_t execute_never : 1;

        // Entry type (manual 6.11.2)
        uint32_t type : 1;

        // Memory region bufferable
        uint32_t bufferable : 1;

        // Memory region cacheable
        uint32_t cacheable : 1;

        // Access permissions (manual 6.5.2)
        uint32_t access_perm : 2;

        // Type extension (manual 6.6.1)
        uint32_t type_ext : 3;

        // 1 if read-only, 0 if read-write (default)
        uint32_t access_perm_ext : 1;

        // Memory region shared between processes
        uint32_t shared : 1;

        // Memory region process-specific
        uint32_t not_global : 1;

        // Memory region base address
        uint32_t base_addr : 20;

    } small_entry;

} l2_entry_t;

typedef struct {
    l1_entry_t entries[L1_TABLE_SIZE];
} l1_page_table_t;

typedef struct {
    l2_entry_t entries[L2_TABLE_SIZE];
} l2_page_table_t;

void enable_vm();

void invalidate_registers();

uint32_t get_l1_index(uint32_t addr);

void enable_vm_mmio(uint32_t n_mib);

void allocate_l2_table(uint32_t addr, uint32_t access_perm);

#endif
