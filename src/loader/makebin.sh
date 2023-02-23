#!/bin/bash

# TODO: does everyone have objcopy arm or can clang do this
arm-none-eabi-objcopy kernel.elf -O binary kernel.bin
