#!/bin/bash

#arm-none-eabi-as -mcpu=arm1176jzf-s -g boot.s -o boot.o # for GCC

# * set target architecture (arm for us)
# * set CPU to what we are targeting
# * don't generate FPU instructions (TODO: is this good?)
clang --target=arm -mcpu=arm1176jzf-s -mfloat-abi=soft -g -c boot.s -o boot.o
