#include <stdarg.h>
#include "types.h"
#include "string.h"
#include "uart.h"

// When adding new types remember to also
// add the switch case in write()
#define LIST_OF_SUPPORTED_FORMAT_TYPES(X) \
X(char) \
X(uint8_t, uint8_t base;) \
X(int8_t, uint8_t base;) \
X(uint16_t, uint8_t base;) \
X(int16_t, uint8_t base;) \
X(uint32_t, uint8_t base;) \
X(int32_t, uint8_t base;) \
X(bool) \
X(string) // Add other types here

// Define some X-macros to reduce code repetition when adding new types
#define TO_ENUM_VARIANT(type, ...) , F_ ## type
#define TO_UNION_FIELD(type, ...) type u_ ## type;
#define TO_STYLE_UNION_FIELD(type, ...) F_Style_ ## type style_ ## type;
#define TO_STYLE_DEFINTION(type, ...) typedef struct F_Style_ ## type { __VA_ARGS__ } F_Style_ ## type;
#define TO_GENERIC_CASE(type, ...) , type: f_arg_ ## type 
#define TO_GENETIC_STYLE_CASE(type, ...) , type: (F_Style_ ## type) {}
#define TO_F_ARGUMENT_BUILDER(typ, ...) F_Argument f_arg_ ## typ(typ value, F_Style_ ## typ style) { \
    F_Value f_value = (F_Value) { .u_ ## typ = value }; \
    F_Style f_style = (F_Style) { .style_ ## typ = style }; \
    return (F_Argument) { .type = F_ ## typ, .value = f_value, .style = f_style }; \
}

// Type of format argument
typedef enum {
    F_none // Used as sentinel at the end of the variable argument list
    LIST_OF_SUPPORTED_FORMAT_TYPES(TO_ENUM_VARIANT)
} F_Type;

// Union to store any type in the same memory location
typedef union F_Value {
    LIST_OF_SUPPORTED_FORMAT_TYPES(TO_UNION_FIELD)
} F_Value;

LIST_OF_SUPPORTED_FORMAT_TYPES(TO_STYLE_DEFINTION)

typedef union F_Style {
    LIST_OF_SUPPORTED_FORMAT_TYPES(TO_STYLE_UNION_FIELD)
} F_Style;

// Pair of value and type for format arguments
typedef struct F_Argument {
    F_Type type; // type of value
    F_Value value; // data of value
    F_Style style; // format style
} F_Argument;

// Sentinel F_Argument at the end of variable argument list
#define SENTINEL_F_ARGUMENT (F_Argument) { .type = F_none, .value = (F_Value) {}, .style= (F_Style) {} }

// Define an F_Argument builder for every type
LIST_OF_SUPPORTED_FORMAT_TYPES(TO_F_ARGUMENT_BUILDER)

// Generic macro which creates the F_Argument with the correct type
#define F(value, ...) _Generic((value) LIST_OF_SUPPORTED_FORMAT_TYPES(TO_GENERIC_CASE)) \
    (value, ((typeof(_Generic((value)LIST_OF_SUPPORTED_FORMAT_TYPES(TO_GENETIC_STYLE_CASE)))) { __VA_ARGS__ }))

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

void write(F_Argument arg) {
    switch (arg.type) {
    case F_char:
        write_char(arg.value.u_char);
        break;

    case F_uint32_t:
        write_uint32_t((uint32_t)arg.value.u_uint32_t, arg.style.style_uint32_t.base);
        break;
    case F_uint16_t:
        write_uint32_t((uint32_t)arg.value.u_uint16_t, arg.style.style_uint16_t.base);
        break;
    case F_uint8_t:
        write_uint32_t((uint32_t)arg.value.u_uint8_t, arg.style.style_uint8_t.base);
        break;

    case F_int32_t:
        write_int32_t((int32_t)arg.value.u_int32_t, arg.style.style_int32_t.base);
        break;
    case F_int16_t:
        write_int32_t((int32_t)arg.value.u_int16_t, arg.style.style_int16_t.base);
        break;
    case F_int8_t:
        write_int32_t((int32_t)arg.value.u_int8_t, arg.style.style_int8_t.base);
        break;

    case F_bool:
        write_bool(arg.value.u_bool);
        break;
    case F_string:
        write_string(arg.value.u_string);
        break;

    case F_none:
        // Do nothing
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
#define print(format_literal, args...) _print_internal(literal_to_string(format_literal), ## args , SENTINEL_F_ARGUMENT)

// Same as `print` except appends a newline.
#define println(format_literal, ...) print(format_literal "\n", __VA_ARGS__)

void _print_internal(string format, ...) {
    // Intialize variable argument list.
    va_list args;
    va_start(args, format);

    // Get first format argument (could be sentinel value if there are no format arguments).
    F_Argument arg = va_arg(args, F_Argument);
    // If there are no format arguments, just print the string.
    if (arg.type == F_none) {
        write_string(format);
        va_end(args);
        return;
    }

    // Scan the format string while there are still format arguments.
    for (uint32_t index = 0; index < format.length; index++) {
        char current_character = format.start[index];
        // Scan for "{}"
        if (current_character == '{' && index + 1 < format.length && format.start[index + 1] == '}') {
            // Skip the opening bracket.
            index++;

            write(arg);

            // Get the next format argument.
            arg = va_arg(args, F_Argument);
            // Check for sentinel value.
            // If there are no more format arguments then just print the rest of the string.
            if (arg.type == F_none) {
                // Skip the closing bracket.
                index++;
                write_string((string) { .start = &format.start[index], .length = format.length - index });
                break;
            }
        }
        else {
            write_char(current_character);
        }
    }

    // Perform cleanup for variable argument list.
    va_end(args);
}
