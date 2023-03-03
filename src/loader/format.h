#include <stdarg.h>
#include "types.h"
#include "string.h"

// Type of format argument
typedef enum {
    F_none, // Used as sentinel at the end of the variable argument list
    F_char,
    F_uint32_t,
    F_uint16_t,
    F_uint8_t,
    F_int32_t,
    F_int16_t,
    F_int8_t,
    F_string,
} F_Type;

// Union to store any type in the same memory location
typedef union F_Value {
    char u_char;
    uint32_t u_uint32_t;
    uint16_t u_uint16_t;
    uint8_t u_uint8_t;
    int32_t u_int32_t;
    int16_t u_int16_t;
    int8_t u_int8_t;
    string u_string;
} F_Value;

// Pair of value and type for format arguments
typedef struct F_Argument {
    F_Type type; // type of value
    F_Value value; // data of value
} F_Argument;

// Sentinel F_Argument at the end of variable argument list
#define SENTINEL_F_ARGUMENT (F_Argument) { .type = F_none, .value = (F_Value) {} }

// Macro to define an F_Argument builder for a given type.
#define f_argument_builder(typ) F_Argument f_arg_ ## typ(typ value) { \
    F_Value f_value = (F_Value) { .u_ ## typ = value }; \
    return (F_Argument) { .type=F_ ## typ, .value=f_value }; \
}
f_argument_builder(char)
f_argument_builder(uint32_t)
f_argument_builder(uint16_t)
f_argument_builder(uint8_t)
f_argument_builder(int32_t)
f_argument_builder(int16_t)
f_argument_builder(int8_t)
f_argument_builder(string)
#undef f_argument_builder

// Generic macro which creates the F_Argument with the correct type.
#define F(value) \
_Generic((value), \
    char: f_arg_char, \
    uint32_t: f_arg_uint32_t, \
    uint16_t: f_arg_uint16_t, \
    uint8_t: f_arg_uint8_t, \
    int32_t: f_arg_int32_t, \
    int16_t: f_arg_int16_t, \
    int8_t: f_arg_int8_t, \
    string: f_arg_string \
) (value)

void write_char(char character) {
    uart_send((uint8_t)character);
}

void write_uint32_t(uint32_t number) {
    if (number == 0) {
        write_char('0');
        return;
    }
    char stack[20]; // 2^64 has fewer or equal??? 20 decimal digits
    char* top = stack;
    while (number > 0) {
        *top = "0123456789"[number % 10];
        top++;
        number /= 10;
    }
    while (top >= stack) {
        write_char(*top);
        top--;
    }
}

void write_int32_t(int32_t number) {
    if (number < 0) {
        write_char('-');
        number = -number;
    }
    write_uint32_t((uint32_t)number);
}

void write_string(string str) {
    for (int i = 0; i < str.length; i++) {
        write_char(str.start[i]);
    }
}

void write(F_Argument arg) {
    switch (arg.type) {
    case F_char:
        write_char(arg.value.u_char);
        break;

    case F_uint32_t:
        write_uint32_t((uint32_t)arg.value.u_uint32_t);
        break;
    case F_uint16_t:
        write_uint32_t((uint32_t)arg.value.u_uint16_t);
        break;
    case F_uint8_t:
        write_uint32_t((uint32_t)arg.value.u_uint8_t);
        break;

    case F_int32_t:
        write_int32_t((int32_t)arg.value.u_int32_t);
        break;
    case F_int16_t:
        write_int32_t((int32_t)arg.value.u_int16_t);
        break;
    case F_int8_t:
        write_int32_t((int32_t)arg.value.u_int8_t);
        break;

    case F_string:
        write_string(arg.value.u_string);
        break;

    case F_none:
    default:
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
#define print(format_literal, ...) _print_internal(literal_to_string(format_literal), __VA_ARGS__, SENTINEL_F_ARGUMENT)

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
