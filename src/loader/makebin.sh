#!/bin/bash

# TODO: does everyone have objcopy arm or can clang do this
arm-none-eabi-objcopy ../os.elf -O binary ./kernel.bin
