#!/bin/bash

# Kill any qemu instances from before
pkill -f qemu-system-arm

# Build the cmake project
cmake                                                \
  -DCMAKE_OBJCOPY=/usr/lib/arm-none-eabi/bin/objcopy \
  -DCMAKE_LINKER=/usr/bin/ld.lld-18                  \
  -DCMAKE_C_COMPILER=clang-18                        \
  -DGDB=gdb-multiarch                                \
  -DCMAKE_ASM_COMPILER=clang-18                      \
  -B build                                           \
  -S .                                               \

cd build

# Start qemu as a waiting process.
make qemu