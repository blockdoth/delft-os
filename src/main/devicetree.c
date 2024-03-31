#include "devicetree.h"


#include "stdlib/cstring.h"
#include "stdlib/mem_utils.h"

#define PRETTY_PRINT 0

#if PRETTY_PRINT
#include "stdlib/format.h"

/**
 * Helper function to generate a prefix for indentation.
 * @param level indent level
 * @return a string of spaces
 */
static string_t indent(const uint8_t level) {
    static char buffer[32];
    size_t i = 0;
    for (size_t j = 0; j < level; j++) {
        // ReSharper disable once CppVariableCanBeMadeConstexpr
        const size_t indent_str_len = 2;
        for (size_t k = 0; k < indent_str_len; k++) {
            const char *indent_str = "  ";
            buffer[i++] = indent_str[k];
        }
    }
    buffer[i] = '\0';
    return (string_t){buffer, i};
}
#endif

/**
 * Parse device tree.
 * @param dtb pointer to the device tree blob
 * @return    a device_info_t struct containing the parsed information
 */
device_info_t parse_device_tree(void *dtb) {
    device_info_t result = {.parse_error = DT_PARSE_SUCCESS};

    const struct fdt_header *fdt = dtb;

    const memory_segment_t dtb_mem = {
        .addr = (uint32_t) dtb,
        .size = swap_endianness(fdt->totalsize)
    };
    result.dtb_range = dtb_mem;

    uint32_t tag;
    void *pos = dtb + swap_endianness(fdt->off_dt_struct);
    char *name = NULL;

#if PRETTY_PRINT
    uint8_t level = 0;
#endif


    while ((tag = swap_endianness(*(uint32_t *) pos)) != FDT_END) {
        pos += sizeof(uint32_t);
        switch (tag) {
            case FDT_BEGIN_NODE: {
                const size_t name_len = zt_strnlen(pos, swap_endianness(fdt->size_dt_struct));
                name = (char *) pos;
#if PRETTY_PRINT
                string_t name_str = {.start = name, .length = name_len};
                print("{}{}", F(indent(level++)), F(name_str));
#endif

                pos = align_address_pow2(pos + name_len + 1, 4);
                break;
            }
            case FDT_PROP: {
                const struct fdt_prop_entry prop = {
                    .len = swap_endianness(*(uint32_t *) pos),
                    .nameoff = swap_endianness(*(uint32_t *) (pos + sizeof(uint32_t))),
                };
                pos += sizeof(struct fdt_prop_entry);
                char *prop_name = dtb + swap_endianness(fdt->off_dt_strings) + prop.nameoff;
                const void *prop_value = pos;
#if PRETTY_PRINT
                string_t prop_name_str = {.start = prop_name, .length = zt_strnlen(prop_name, 32)};
                println("{}{}", F(indent(level)), F(prop_name_str));
#endif

                pos = align_address_pow2(pos + prop.len, 4);
                if (
                    name != NULL
                    && zt_strnmatch("memory@0", name, 9) == 0
                    && zt_strnmatch("reg", prop_name, 4) == 0
                ) {
                    const memory_segment_t mem = {
                        .addr = swap_endianness(*(uint32_t *) prop_value),
                        .size = swap_endianness(*(uint32_t *) (prop_value + sizeof(uint32_t)))
                    };
                    result.memory_map[result.memory_map_size++] = mem;
                }
                break;
            }
            case FDT_END_NODE:
#if PRETTY_PRINT
                println("{}end", F(indent(--level)));
#endif
            case FDT_NOP:
                break;
            default:
                result.parse_error = DT_PARSE_ERROR_UNKNOWN_TAG;
                return result;
        }
    }

    return result;
}
