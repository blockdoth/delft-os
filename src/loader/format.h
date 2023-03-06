#include <stdarg.h>
#include "types.h"
#include "string.h"
#include "uart.h"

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
X(string,) // Add other types here

// Define some X-macros to reduce code repetition when adding new types
#define TO_TYPE_ENUM_VARIANT(type, _) F_type_ ## type,
#define TO_VALUE_UNION_FIELD(type, _) type F_value_ ## type;
#define TO_STYLE_UNION_FIELD(type, _) F_Style_ ## type F_style_ ## type;
#define TO_STYLE_STRUCT_DEFINTION(type, style_fields) typedef struct F_Style_ ## type { style_fields } F_Style_ ## type;
#define TO_GENERIC_BUILDER_CASE(type, _) , type: F_Argument_from_ ## type 
#define TO_GENERIC_STYLE_CASE(type, _) , type: (F_Style_ ## type) {}
#define TO_F_ARGUMENT_BUILDER(typ, _) F_Argument F_Argument_from_ ## typ(typ value, F_Style_ ## typ style) { \
    F_Value f_value = (F_Value) { .F_value_ ## typ = value }; \
    F_Style f_style = (F_Style) { .F_style_ ## typ = style }; \
    return (F_Argument) { .type = F_type_ ## typ, .value = f_value, .style = f_style }; \
}

// Type of format argument
typedef enum {
    LIST_OF_SUPPORTED_FORMAT_TYPES(TO_TYPE_ENUM_VARIANT)
} F_Type;

// Union to store any type in the same memory location
typedef union F_Value {
    LIST_OF_SUPPORTED_FORMAT_TYPES(TO_VALUE_UNION_FIELD)
} F_Value;

// Define F_Style_{type} struct for each supported type
LIST_OF_SUPPORTED_FORMAT_TYPES(TO_STYLE_STRUCT_DEFINTION)

// Union over all F_Style_{type} structs
typedef union F_Style {
    LIST_OF_SUPPORTED_FORMAT_TYPES(TO_STYLE_UNION_FIELD)
} F_Style;

// Stores value, type, and style of format arguments
typedef struct F_Argument {
    F_Type type; // type of value
    F_Value value; // data of value
    F_Style style; // format style
} F_Argument;

// Define an F_Argument_from_{type} for every type
// These functions construct an F_Argument from the given type (and style)
LIST_OF_SUPPORTED_FORMAT_TYPES(TO_F_ARGUMENT_BUILDER)

// Generic macro which creates the F_Argument with the correct type
#define F(value, ...) _Generic((value) LIST_OF_SUPPORTED_FORMAT_TYPES(TO_GENERIC_BUILDER_CASE)) \
    (value, ((typeof(_Generic((value)LIST_OF_SUPPORTED_FORMAT_TYPES(TO_GENERIC_STYLE_CASE)))) { __VA_ARGS__ }))

// ===
// write_{type} functions
// These should really be in a C file, but I had linker issues
// ===

void write_char(char character) {
    uart_send((uint8_t)character);
}

void write_uint32_t(uint32_t number, uint8_t base) {
    if (number == 0) {
        write_char('0');
        return;
    }
    char stack[64]; // worst case we display binary which has at most 64 digits
    char* top = stack;
    while (number > 0) {
        // Ugly switch case because otherwise clang generates calls to `__aeabi_uidivmod`
        uint32_t div;
        uint32_t rem;
        switch (base) {
        case 2:
            div = number / 2;
            rem = number % 2;
            break;
        case 8:
            div = number / 8;
            rem = number % 8;
            break;
        case 16:
            div = number / 16;
            rem = number % 16;
            break;
        case 36:
            div = number / 36;
            rem = number % 36;
            break;
        default:
            div = number / 10;
            rem = number % 10;
        }

        *top = "0123456789abcdefghijklmnopqrstuvwxyz"[rem];
        top++;
        number = div;
    }
    while (top-- > stack) {
        write_char(*top);
    }
}

void write_int32_t(int32_t number, uint8_t base) {
    if (number < 0) {
        write_char('-');
        // Does not do anything for INT_MIN,
        // but conversion to uint32_t handles that case correctly
        number = -number;
    }
    write_uint32_t((uint32_t)number, base);
}

void write_string(string str) {
    for (int i = 0; i < str.length; i++) {
        write_char(str.start[i]);
    }
}

void write_bool(bool boolean) {
    if (boolean) {
        write_string(literal_to_string("true"));
    } else {
        write_string(literal_to_string("false"));
    }
}

// Big write function which has a case for every supported format argument type.
// Based on the type of the argument, a different write_{type} function is used.
void write(F_Argument arg) {
    switch (arg.type) {
    case F_type_char:
        write_char(arg.value.F_value_char);
        break;
    case F_type_uint8_t:
        write_uint32_t((uint32_t)arg.value.F_value_uint8_t, arg.style.F_style_uint8_t.base);
        break;
    case F_type_int8_t:
        write_int32_t((int32_t)arg.value.F_value_int8_t, arg.style.F_style_int8_t.base);
        break;
    case F_type_uint16_t:
        write_uint32_t((uint32_t)arg.value.F_value_uint16_t, arg.style.F_style_uint16_t.base);
        break;
    case F_type_int16_t:
        write_int32_t((int32_t)arg.value.F_value_int16_t, arg.style.F_style_int16_t.base);
        break;
    case F_type_uint32_t:
        write_uint32_t(arg.value.F_value_uint32_t, arg.style.F_style_uint32_t.base);
        break;
    case F_type_int32_t:
        write_int32_t(arg.value.F_value_int32_t, arg.style.F_style_int32_t.base);
        break;
    case F_type_bool:
        write_bool(arg.value.F_value_bool);
        break;
    case F_type_string:
        write_string(arg.value.F_value_string);
        break;
    }
}

// User-facing macro to call when you want to print something.
// 
// Example:
// ```c
// print(
//     "format {} arguments, this one uses {}",
//     F(literal_to_string("some")),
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
//     "binary: {}, octal: {}, hex: {}",
//     F(123, .base = 2),
//     F(456, .base = 8),
//     F(789, .base = 16)
// );
// ```
// would print this
// ```text
// binary: 1111011, octal: 710, hex: 315
// ```
#define print(format_literal, ...) _print_internal( \
    literal_to_string(format_literal), \
    sizeof((F_Argument[]){__VA_ARGS__}) / sizeof(F_Argument), \
    (F_Argument[]){__VA_ARGS__} \
)

// Same as `print` except it appends a newline.
// See the documentation for `print` for more information.
#define println(format_literal, ...) print(format_literal "\n", __VA_ARGS__)

// Receives a format string, the number of variable arguments, and an array of arguments.
void _print_internal(string format, uint32_t arg_num, F_Argument args[static arg_num]) {
    // If there are no format arguments, just print the string.
    if (arg_num == 0) {
        write_string(format);
        return;
    }
    // Keep track of how many arguments we've used.
    uint32_t arg_index = 0;

    // Scan the format string while there are still format arguments.
    for (uint32_t index = 0; index < format.length; index++) {
        char current_character = format.start[index];
        // Scan for "{}"
        if (current_character == '{' && index + 1 < format.length && format.start[index + 1] == '}') {
            // Skip the opening bracket.
            index++;

            F_Argument arg = args[arg_index++];
            write(arg);

            // If there are no more format arguments then just print the rest of the string.
            if (arg_index >= arg_num) {
                // Skip the closing bracket.
                index++;
                write_string((string) { .start = &format.start[index], .length = format.length - index });
                return;
            }
        } else {
            write_char(current_character);
        }
    }
}
