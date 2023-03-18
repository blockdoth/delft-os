#ifndef H_DEVICETREE
#define H_DEVICETREE

#include "../stdlib/types.h"
#include "../loader/mailbox.h"

#define DTB_MAGIC 0xd00dfeed
#define FDT_BEGIN_NODE 0x00000001
#define FDT_END_NODE 0x00000002
#define FDT_PROP 0x00000003
#define FDT_NOP 0x00000004
#define FDT_END 0x00000009

#define DTB_MMAP_CAP 10

struct fdt_header {
    uint32_t magic;
    uint32_t totalsize;
    uint32_t off_dt_struct;
    uint32_t off_dt_strings;
    uint32_t off_mem_rsvmap;
    uint32_t version;
    uint32_t last_comp_version;
    uint32_t boot_cpuid_phys;
    uint32_t size_dt_strings;
    uint32_t size_dt_struct;
};

enum DT_PARSE_RESULT {
    DT_PARSE_SUCCESS,
    DT_PARSE_ERROR_MMAP_SMALL
};

typedef struct device_info_t {
    memory_segment_t dtb_range;
    memory_segment_t memory_map[DTB_MMAP_CAP];
    size_t memory_map_size;
    uint8_t parse_error;
} device_info_t;

device_info_t parse_device_tree(void* dtb);

#endif
