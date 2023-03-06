#include "uart.h"
#include "format.h"

int fib(int n, int mem[]);

int main(int x) {
    uart_init();

    // Below are a bunch of print examples, feel free to remove.

    println("x = {}", F(x));

    // If there are more holes "{}" than format arguments, they will be printed
    println(
        "My name is {} and I am {} years old. {} {} {}",
        F(literal_to_string("Will")),
        F(21),
        F(literal_to_string("hi")),
        F(-123)
    );

    // Initialize mem with zeros
    int mem[x + 1];
    for (int i = 0; i < x + 1; i++) {
        mem[i] = 0;
    }
    // Printing result of expression
    println("fib(x) = {}", F(fib(x, mem)));

    // Print mem array
    print("{"); // Incomplete bracket is fine
    for (int i = 0; i < x; i++) {
        print("{}, ", F(mem[i]));
    }
    println("{}}", F(mem[x]));

    // Showcase different bases
    int num = fib(x, mem);
    println(
        "binary      = {}\n"
        "octal       = {}\n"
        "decimal     = {}\n"
        "hexadecimal = {}\n"
        "base-36     = {}",
        F(num, .base = 2),
        F(num, .base = 8),
        F(num, .base = 10),
        F(num, .base = 16),
        F(num, .base = 36)
    );

    println(
        "binary: {}, octal: {}, hex: {}",
        F(123, .base = 2),
        F(456, .base = 8),
        F(789, .base = 16)
    );

    println("boolean? {} {}", F((bool)1), F((bool)0), F(literal_to_string("extra argument is ignored")));

    println(
        "character = {}\n"
        "string = {}\n"
        "number = {}\n"
        "boolean = {}",
        F((char)'W'),
        F(literal_to_string("hi")),
        F(-1234),
        F((bool)1)
    );

    println("not enough args {} {} {}", F(1));
    println("too many args {}", F(2), F(3));
    println("I want to print brackets {{}", F((char)'}'));
    println(
        "weird bases {} {} {} default to 10",
        F(42, .base = 0),
        F(42, .base = -1),
        F(42, .base = 40)
    );

    println("INT_MIN = {}", F(INT32_MIN));
    println("UINT_MAX = {}", F(UINT32_MAX));

    // Fails because it forgets the F() macro.
    // -Werror=missing-braces is required
    // print("{} {}", 1, 2);

    return 0;
}

int fib(int n, int mem[]) {
    if (n <= 1) {
        return n;
    }
    if (mem[n] != 0) {
        return mem[n];
    }

    mem[n] = fib(n - 1, mem) + fib(n - 2, mem);
    return mem[n];
}
