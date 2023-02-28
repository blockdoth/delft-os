#include "uart.h"
int fib(int n, int mem[]);

int main(int x) {
    int mem[x + 1];
    uart_init();
    for (int i = 0; i < 1337; ++i) {
        uart_send('A');
    }
    return fib(x, mem) + 1;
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
