#include "uart.h"
#include "format.h"

int fib(int n, int mem[]);

int main(int x) {
    uart_init();

    println(
        "My name is {} and I am {} years old. {} {} {}",
        F(literal_to_string("Will")),
        F(21),
        F(literal_to_string("hi")),
        F(-123)
    );

    int mem[x + 1];
    println("fib(x) = {}", F(fib(x, mem)));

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
