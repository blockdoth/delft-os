#!/bin/bash

# TODO: use clang
# * no system startup files
# * no linking with libc
# * generate .map file as linker output -> we can use this to check where the linker put the different sections
arm-none-eabi-gcc -T kernel.ld -nostartfiles -nolibc -Wl,-Map,kernel.map boot.o -o kernel.elf
