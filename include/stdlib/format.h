// ReSharper disable CppUnusedIncludeDirective
#ifndef FORMAT_H
#define FORMAT_H

#include <stdarg.h>
#include "types.h"
#include "string.h"
#include "../hardware/uart.h"

// When adding new types remember to also
// add the switch case in write()
#define LIST_OF_SUPPORTED_FORMAT_TYPES(X) \
X(char,) \
X(uint8_t, uint8_t base;) \
X(int8_t, uint8_t base;) \
X(uint16_t, uint8_t base;) \
X(int16_t, uint8_t base;) \
X(uint32_t, uint8_t base;) \
X(int32_t, uint8_t base;) \
X(bool,) \
X(string_t,) // Add other types here

// Define some X-macros to reduce code repetition when adding new types
#define TO_TYPE_ENUM_VARIANT(type, _) __FORMAT_TYPE_ ## type,
#define TO_DATA_STRUCT_DEFINTION(type, style_fields) struct __format_data_ ## type { type value; style_fields };
#define TO_DATA_UNION_FIELD(type, _) struct __format_data_ ## type d_ ## type;
#define TO_GENERIC_BUILDER_CASE(type, _) , type: __format_argument_from_ ## type
#define TO_GENERIC_DATA_CASE(type, _) , type: (struct __format_data_ ## type) {}
#define TO_FORMAT_ARGUMENT_BUILDER(typ, _) \
static inline __format_argument_t __format_argument_from_ ## typ(struct __format_data_ ## typ data) { \
    __format_data_t f_data = (__format_data_t) { .d_ ## typ = data }; \
    return (__format_argument_t) { .type = __FORMAT_TYPE_ ## typ, .data = f_data }; \
}

// Type of format argument
typedef enum {
    LIST_OF_SUPPORTED_FORMAT_TYPES(TO_TYPE_ENUM_VARIANT)
} __format_type_t;

// Define __format_data_{type} struct for each supported type
// These structs store the data and any style modifiers for each type
LIST_OF_SUPPORTED_FORMAT_TYPES(TO_DATA_STRUCT_DEFINTION)

// Union over all __format_data_{type} structs
typedef union {
    LIST_OF_SUPPORTED_FORMAT_TYPES(TO_DATA_UNION_FIELD)
} __format_data_t;

// Stores value, type, and style of format arguments
typedef struct {
    __format_type_t type; // type of value
    __format_data_t data; // data of value (value itself + style modifiers)
} __format_argument_t;

// Define an __format_argument_from_{type} for every type
// These functions construct an __format_argument_t from the given type
LIST_OF_SUPPORTED_FORMAT_TYPES(TO_FORMAT_ARGUMENT_BUILDER)

// Generic macro which creates the __format_argument_t with the correct type
#define F(val, ...) _Generic((val) LIST_OF_SUPPORTED_FORMAT_TYPES(TO_GENERIC_BUILDER_CASE)) \
    ((typeof(_Generic((val) LIST_OF_SUPPORTED_FORMAT_TYPES(TO_GENERIC_DATA_CASE)))) { .value = val, __VA_ARGS__ })

// Undefine macros to avoid polluting the global namespace
#undef TO_TYPE_ENUM_VARIANT
#undef TO_DATA_STRUCT_DEFINTION
#undef TO_DATA_UNION_FIELD
#undef TO_FORMAT_ARGUMENT_BUILDER

void write_char(char character);

void write_uint32(uint32_t number, uint8_t base);

void write_int32(int32_t number, uint8_t base);

void write_string(string_t string);

void write_bool(bool boolean);

// Big write function which has a case for every supported format argument type.
// Based on the type of the argument, a different write_{type} function is used.
void write(__format_argument_t arg);

// User-facing macro to call when you want to print something.
// 
// Example:
// ```c
// print(
//     "format {} arguments, this one uses {}",
//     F(to_string("some")),
//     F(2)
// );
// ```
// would print this
// ```text
// format some arguments, this one uses 2
// ```
//
// You can also use style modifiers like so:
// ```c
// print(
//     "binary: {}, hex: {}",
//     F(123, .base = 2),
//     F(789, .base = 16)
// );
// ```
// would print this
// ```text
// binary: 1111011, hex: 315
// ```
#define print(format_literal, ...) __print_internal( \
    to_string(format_literal), \
    sizeof((__format_argument_t[]){__VA_ARGS__}) / sizeof(__format_argument_t), \
    (__format_argument_t[]){__VA_ARGS__} \
)

// Same as `print` except it appends a newline.
// See the documentation for `print` for more information.
#define println(format_literal, ...) print(format_literal "\n", __VA_ARGS__)

// User-facing macro that is useful for debugging expressions.
// Wrap an expression with this macro to see it printed
// along with the file name and line number.
//
// Example:
// ```c
// int num = debug(fib(x, mem));
// ```
// would print this
// ```text
// main.c:41 fib(x, mem) = 267914296
// ```
//
// Format arguments are also allowed:
// ```c
// int x = debug(123, .base = 16);
// ```
// would print this
// ```text
// main.c:42 123 = 7b
// ```
#define debug(expr, ...) ({ \
    typeof(expr) _evaluated = expr; \
    println(__FILE__ ":{} " #expr " = {}", F(__LINE__), F(_evaluated, __VA_ARGS__)); \
    _evaluated; \
})

// Receives a format string, the number of variable arguments, and an array of arguments.
void __print_internal(string_t format, uint32_t arg_num, __format_argument_t args[static arg_num]);

/**
 * Helper function to generate a prefix for indentation.
 * @param level indent level
 * @return a string of spaces
 */
inline string_t indent(const uint8_t level) {
    return (string_t){"                                                                 ", level * 2};
}

#endif
