#!/bin/bash

# TODO: better QEMU setup

# qemu-system-arm -kernel kernel.elf -m 512M -serial stdio -monitor none -M raspi0 -cpu arm1176 -nographic # without debugging, but not much will be seen for now
qemu-system-arm -kernel kernel.elf -m 512M -serial stdio -monitor none -M raspi0 -cpu arm1176 -nographic -S -s # with debugging, start `arm-none-eabi-gdb -ex "target remote localhost:1234"` after this
