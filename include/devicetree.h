#ifndef DEVICETREE_H
#define DEVICETREE_H

#include "stdlib/types.h"
#include "mailbox.h"

// Device tree magic value
#define DTB_MAGIC       0xd00dfeed

// Token types
#define FDT_BEGIN_NODE  0x1
#define FDT_END_NODE    0x2
#define FDT_PROP        0x3
#define FDT_NOP         0x4
#define FDT_END         0x9

#define DTB_MMAP_CAP 10

/**
 * Device tree header.
 */
struct fdt_header {
    // Magic value: 0xd00dfeed
    uint32_t magic;
    // Total size of the DTB, including the header
    uint32_t totalsize;
    // Offset to the structure from the start of the header
    uint32_t off_dt_struct;
    // Offset to the strings from the start of the header
    uint32_t off_dt_strings;
    // Offset to the memory reservation map from the start of the header
    uint32_t off_mem_rsvmap;
    // Version of the DTB
    uint32_t version;
    // Last compatible version
    uint32_t last_comp_version;
    // Boot CPU ID
    uint32_t boot_cpuid_phys;
    // Size of the strings block
    uint32_t size_dt_strings;
    // Size of the structure block
    uint32_t size_dt_struct;
};

/**
 * Represents a property entry in the device tree.
 */
struct fdt_prop_entry {
    // Length of the property value in bytes
    uint32_t len;
    // Offset to the property name from the start of the strings block
    uint32_t nameoff;
};

enum dt_parse_result {
    DT_PARSE_SUCCESS,
    DT_PARSE_ERROR_UNKNOWN_TAG,
};

typedef struct {
    memory_segment_t dtb_range;
    memory_segment_t memory_map[DTB_MMAP_CAP];
    size_t memory_map_size;
    enum dt_parse_result parse_error;
} device_info_t;

device_info_t parse_device_tree(void *dtb);

#endif
