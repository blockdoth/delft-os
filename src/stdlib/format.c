#include "format.h"

void write_char(char character) {
    uart_send((uint8_t)character);
}

void write_uint32(uint32_t number, uint8_t base) {
    if (number == 0) {
        write_char('0');
        return;
    }
    char stack[32]; // worst case we display binary which has at most 32 digits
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
        case 16:
            div = number / 16;
            rem = number % 16;
            break;
        default: // base 10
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

void write_int32(int32_t number, uint8_t base) {
    uint32_t unsigned_number = (uint32_t)number;
    if (number < 0) {
        write_char('-');
        unsigned_number = UINT32_MAX - unsigned_number + 1;
    }
    write_uint32(unsigned_number, base);
}

void write_string(string_t string) {
    for (size_t i = 0; i < string.length; i++) {
        write_char(string.start[i]);
    }
}

void write_bool(bool boolean) {
    if (boolean) {
        write_string(to_string("true"));
    } else {
        write_string(to_string("false"));
    }
}

void write(__format_argument_t arg) {
    __format_data_t data = arg.data;
    switch (arg.type) {
    case __FORMAT_TYPE_char:
        write_char(data.d_char.value);
        break;
    case __FORMAT_TYPE_uint8_t:
        write_uint32((uint32_t)data.d_uint8_t.value, arg.data.d_uint8_t.base);
        break;
    case __FORMAT_TYPE_int8_t:
        write_int32((int32_t)data.d_int8_t.value, arg.data.d_int8_t.base);
        break;
    case __FORMAT_TYPE_uint16_t:
        write_uint32((uint32_t)data.d_uint16_t.value, arg.data.d_uint16_t.base);
        break;
    case __FORMAT_TYPE_int16_t:
        write_int32((int32_t)data.d_int16_t.value, arg.data.d_int16_t.base);
        break;
    case __FORMAT_TYPE_uint32_t:
        write_uint32(data.d_uint32_t.value, arg.data.d_uint32_t.base);
        break;
    case __FORMAT_TYPE_int32_t:
        write_int32(data.d_int32_t.value, arg.data.d_int32_t.base);
        break;
    case __FORMAT_TYPE_bool:
        write_bool(data.d_bool.value);
        break;
    case __FORMAT_TYPE_string_t:
        write_string(data.d_string_t.value);
        break;
    }
}

// Receives a format string, the number of variable arguments, and an array of arguments.
void __print_internal(string_t format, uint32_t arg_num, __format_argument_t args[static arg_num]) {
    // If there are no format arguments, just print the string.
    if (arg_num == 0) {
        write_string(format);
        return;
    }
    // Keep track of how many arguments we've used.
    uint32_t arg_index = 0;

    // Scan the format string while there are still format arguments.
    for (size_t index = 0; index < format.length; index++) {
        char current_character = format.start[index];
        // Scan for "{}"
        if (current_character == '{' && index + 1 < format.length && format.start[index + 1] == '}') {
            // Skip the opening bracket.
            index++;

            __format_argument_t arg = args[arg_index++];
            write(arg);

            // If there are no more format arguments then just print the rest of the string.
            if (arg_index >= arg_num) {
                // Skip the closing bracket.
                index++;
                write_string((string_t) { .start = &format.start[index], .length = format.length - index });
                return;
            }
        } else {
            write_char(current_character);
        }
    }
}
