#include "devicetree.h"

// strlen for zero terminated strings
// will return str size without zero terminator
size_t zt_strlen(char* str) {
    size_t count = 0;
    while (*str++ != '\0') ++count;
    return count;
}

// strncmp for zero terminated strings
// will return 0 if strings up to length `n` are matching
// will return 1 in all other cases
uint8_t zt_strncmp(char* s1, char* s2, size_t n) {
    ++n;
    while (--n > 0 && *s1++ == *s2++) ;
    return (n == 0) ? 0 : 1;
}

// Compiler will optimize this to the single instruction `rev`
uint32_t swap_endianness(uint32_t num) {
    uint32_t b0,b1,b2,b3;
    b0 = (num & 0x000000ff) << 24u;
    b1 = (num & 0x0000ff00) << 8u;
    b2 = (num & 0x00ff0000) >> 8u;
    b3 = (num & 0xff000000) >> 24u;
    return b0 | b1 | b2 | b3;
}

// align to 32bit boundary
void* al(void* ptr) {
    return (void*)(-4 & ((uint64_t)ptr + 4) - 1);
}

char* resolve_strings(struct fdt_header* dtb, uint32_t offset) {
    return (char*)((void*)dtb + swap_endianness(dtb->off_dt_strings) + offset);
}

uint8_t parse_reg_field(void* field, memory_segment_t* arr, size_t* arr_length, size_t arr_capacity, size_t field_size) {
    if (arr_capacity == 0) return 1;

    memory_segment_t* eptr = (memory_segment_t*)(field);
    while (field_size != 0 && *arr_length < arr_capacity) {
        memory_segment_t block = {.addr = swap_endianness(eptr->addr), .size = swap_endianness(eptr->size)};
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
device_info_t parse_dev_tree(struct fdt_header* dtb, void* start) {
    device_info_t result;
    result.parse_error = DT_PARSE_SUCCESS;

    // Put the DTB range in the result in order, might be useful later to copy it somewhere else
    memory_segment_t dtb_range = {.addr = (uint32_t)dtb, .size = swap_endianness(dtb->totalsize)};
    result.dtb_range = dtb_range;

    uint32_t tag = swap_endianness(*((uint32_t*) start));
    char* last_name = NULL;
    while (tag != FDT_END) {
        if (tag == FDT_BEGIN_NODE) {
            size_t name_size = zt_strlen((char*)(start + sizeof(uint32_t)));
            last_name = (char*)(start + sizeof(uint32_t));
            start = al(start + sizeof(uint32_t) + name_size + 1); // +1 for null byte
        } else if (tag == FDT_END_NODE || tag == FDT_NOP) {
            // we just skip over these nodes
            start += sizeof(uint32_t);
        } else if (tag == FDT_PROP) {
            uint32_t value_length = swap_endianness(*((uint32_t*)start + 1));
            uint32_t name_offset = swap_endianness(*((uint32_t*)start + 2));
            void* prop_value = (void*)(start + 3 * sizeof(uint32_t));
            char* prop_name = resolve_strings(dtb, name_offset);
            if (last_name != NULL && zt_strncmp("memory", last_name, 6) == 0 && zt_strncmp("reg", prop_name, 3) == 0) {
                // Look for memory segments with the reg field
                uint8_t p_result = parse_reg_field(prop_value, &result.memory_map[result.memory_map_size], &result.memory_map_size, DTB_MMAP_CAP, value_length);
                if (p_result) result.parse_error = DT_PARSE_ERROR_MMAP_SMALL;
            }
            start = al((void*)prop_value + value_length);
        } else {
            // should not happen
            break;
        }
        tag = swap_endianness(*((uint32_t*) start));
    }

    return result;
}


// Return device information from a flat DTB blob
device_info_t parse_device_tree(void* dtb) {
    struct fdt_header* fdt = (struct fdt_header*) dtb;
    return parse_dev_tree(fdt, dtb + swap_endianness(fdt->off_dt_struct));
}
