#include "devicetree.h"


#include "stdlib/cstring.h"
#include "stdlib/format.h"
#include "stdlib/mem_utils.h"

char *resolve_strings(struct fdt_header *dtb, uint32_t offset) {
    return (void *) dtb + swap_endianness(dtb->off_dt_strings) + offset;
}

uint8_t parse_reg_field(
    void *field, memory_segment_t *arr, size_t *arr_length, size_t arr_capacity, size_t field_size
) {
    if (arr_capacity == 0) return 1;

    const memory_segment_t *eptr = (memory_segment_t *) field;
    while (field_size != 0 && *arr_length < arr_capacity) {
        const memory_segment_t block = {.addr = swap_endianness(eptr->addr), .size = swap_endianness(eptr->size)};
        arr[*arr_length] = block;
        eptr++;
        (*arr_length)++;
        field_size -= sizeof(memory_segment_t);
    }

    // If we consume all the information then success
    if (field_size == 0) return 0;

    // Otherwise we fail, since it must be that the max array length was reached, but there are more blocks to put
    return 1;
}

// Get interesting information from the device tree
device_info_t parse_dev_tree(struct fdt_header *dtb, void *start) {
    device_info_t result;
    result.parse_error = DT_PARSE_SUCCESS;

    // Put the DTB range in the result in order, might be useful later to copy it somewhere else
    const memory_segment_t dtb_range = {.addr = (uint32_t) dtb, .size = swap_endianness(dtb->totalsize)};
    result.dtb_range = dtb_range;

    uint32_t tag = swap_endianness(*(uint32_t *) start);
    char *last_name = NULL;


    while (tag != FDT_END) {
        switch (tag) {
            case FDT_BEGIN_NODE: {
                const size_t name_size = zt_strnlen(start + sizeof(uint32_t), dtb_range.size);
                last_name = (char *) (start + sizeof(uint32_t));
                start = align_address_pow2(start + sizeof(uint32_t) + name_size + 1, 4); // +1 for null byte
                break;
            }
            case FDT_END_NODE:
            case FDT_NOP:
                // we just skip over these nodes
                start += sizeof(uint32_t);
                break;
            case FDT_PROP: {
                const uint32_t value_length = swap_endianness(*((uint32_t *) start + 1));
                const uint32_t name_offset = swap_endianness(*((uint32_t *) start + 2));
                void *prop_value = start + 3 * sizeof(uint32_t);
                char *prop_name = resolve_strings(dtb, name_offset);
                if (last_name != NULL
                    && zt_strnmatch("memory@0", last_name, 9) == 0
                    && zt_strnmatch("reg", prop_name, 4) == 0
                ) {
                    // Look for memory segments with the reg field
                    const uint8_t p_result = parse_reg_field(
                        prop_value,
                        &result.memory_map[result.memory_map_size],
                        &result.memory_map_size,
                        DTB_MMAP_CAP,
                        value_length
                    );
                    if (p_result)
                        result.parse_error = DT_PARSE_ERROR_MMAP_SMALL;
                }
                start = align_address_pow2(prop_value + value_length, 4);
                break;
            }
            default:
                // catastrophic failure
                print("Unknown tag: {}\n", F(tag));
                break;
        }
        tag = swap_endianness(*(uint32_t *) start);
    }

    return result;
}


// Return device information from a flat DTB blob
device_info_t parse_device_tree(void *dtb) {
    struct fdt_header *fdt = dtb;
    return parse_dev_tree(fdt, dtb + swap_endianness(fdt->off_dt_struct));
}
